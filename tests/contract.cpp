// SPDX-License-Identifier: GPL-3.0-or-later
#include "module.hpp"
#include "model.hpp"
#include <algorithm>
#include <array>
#include <fstream>
#include <string>
#include <vector>
using std::string;
static constexpr bool armenian = model::periods == 13;
static constexpr int periods = armenian ? 13 : 12;
static constexpr int64_t min_day = armenian ? -9223372036852852647LL : -784350575245LL;
static constexpr int64_t max_day = armenian ? 9223372036854775806LL : 784354017364LL;
static int length(int64_t y,int m) {
    if constexpr (armenian) return m==13 ? 5 : 30;
    constexpr int months[]={31,30,30,31,30,30,31,30,30,31,30,31};
    return months[m-1]+(m==6 && y%4==0 && (y%100!=0 || y%400==0));
}
// Independent test oracle. Count Gregorian leap years before January,
// then sum actual month lengths. Wide products also cover Armenian edges.
static __int128_t coordinate(int64_t year,int month,int day) {
    __int128_t start=1922868+(__int128_t(year)-1)*365;
    if constexpr (!armenian) {
        const auto n=year-1;
        auto divide=[n](int by){return n/by-(n%by<0);};
        start=1721426+__int128_t(n)*365+divide(4)-divide(100)+divide(400);
    }
    for(int m=1;m<month;++m) start+=length(year,m);
    return start+day-1;
}
static void moves(const API* p,int64_t j,int64_t y,int m,int d,int32_t delta) {
    for(bool years:{false,true}) {
        int64_t Y=y;int M=m;
        if (years) Y+=delta;
        else {
            const int64_t offset=int64_t(m)-1+delta;
            Y+=offset/periods;
            M=int(offset%periods)+1;
            if(M<1){M+=periods;--Y;}
        }
        auto expected=coordinate(Y,M,std::min(d,length(Y,M)));
        int64_t actual=77;
        const bool valid=expected>=min_day && expected<=max_day;
        CHECK((years?p->add_years:p->add_periods)(p,j,delta,&actual)==valid);
        CHECK(actual==(valid ? expected : 77));
    }
}
static void check_day(const API* p,int64_t j,int64_t y,int m,int d) {
    Fields value{};
    CHECK(p->fields_from_jdn(p,j,&value));
    const bool extra=armenian ? m==13 : ((m==6 || m==12) && d==31);
    CHECK(value.year==y && value.month==m && value.day==d && !value.auxiliary && value.special==extra);
    int64_t back=0;
    CHECK(model::encode(y,m,d,back) && back==j);
    CHECK(p->period_start(p,j,&back) && back==j-d+1);
    for(int delta:{-1,0,1}) moves(p,j,y,m,d,delta);
    if(d==1 || extra) for(int delta:{INT32_MIN,INT32_MAX,-25,25}) moves(p,j,y,m,d,delta);
}
static void invalid(const API* p, int64_t j) {
    Fields f{78,9,1,77,true};const auto before=f;
    int64_t target=13;
    CHECK(!p->fields_from_jdn(p,j,&f) && f.year==before.year && f.month==9 &&
          f.day==1 && f.auxiliary==77 && f.special);
    CHECK(!p->period_start(p,j,&target) && target==13);
    CHECK(!p->add_periods(p,j,1,&target) && target==13);
    CHECK(!p->add_years(p,j,-1,&target) && target==13);
    for(int k=1;k<=5;++k) {
        std::array<char,128> out{};out.fill('!');auto initial=out;size_t n=92;
        CHECK(!p->format(p,j,Part(k),out.data(),out.size(),&n) && out==initial && n==92);
    }
}
static unsigned pairs{};
static void expect(const API* p,int64_t j,int part,const string& want) {
    const size_t count=want.size();
    std::array<char,128> text{};text.fill('~');auto start=text;
    size_t n=9921;
    CHECK(!p->format(p,j,Part(part),text.data(),count,&n) && text==start && n==9921);
    CHECK(p->format(p,j,Part(part),text.data(),count+1,&n) && n==count);
    CHECK(want==text.data() && text[count+1]=='~');
    CHECK(p->format(p,j,Part(part),text.data(),count+1,nullptr));
    ++pairs;
}
static void locale(const API* p,const string& key,const string& alias) {
    std::ifstream file("i18n/"+key+".po");
    std::vector<string> names;
    for(string s;std::getline(file,s);)
        if(s.starts_with("msgstr \"") && s.size()>9) names.push_back(s.substr(8,s.size()-9));
    CHECK(names.size()==(armenian?13u:14u));
    CHECK(setenv("LANGUAGE",alias.c_str(),1)==0);
    for(int m=1;m<=periods;++m) {
        const int d=length(2024,m);
        for(int day:{1,d}) {
            const auto j=int64_t(coordinate(2024,m,day));
            bool special=!armenian && (m==6 || m==12) && day==31;
            string number=std::to_string(day);
            string whole=special ? names[m==6?12:13]+", 2024" : number+" "+names[m-1]+" 2024";
            expect(p,j,1,special ? (m==6 ? "L" : "W") : number);
            expect(p,j,2,names[m-1]);expect(p,j,3,"2024");
            expect(p,j,4,whole);expect(p,j,5,whole);
        }
    }
}
int main(int argc,char** argv) {
    CHECK(argc==2);Module so(argv[1],model::id,model::name);const auto p=so.p;
    const int first_year=armenian ? -199 : 2000;
    int64_t j=armenian ? 1922868-200*365 : 2451545;
    int64_t days=0;
    for(int year=first_year;year<first_year+400;++year) {
        for(int m=1;m<=periods;++m)for(int d=1;d<=length(year,m);++d) {
            check_day(p,j++,year,m,d);++days;
        }
    }
    CHECK(days==(armenian ? 146000 : 146097));
    // Invert the extremes with a monotone search, independent of the provider.
    for(int i=0;i<740;++i)for(auto endpoint:{min_day+i,max_day-i}) {
        int64_t lo=-30000000000000000LL,hi=30000000000000000LL;
        while(lo+1<hi) {const auto mid=lo+(hi-lo)/2;
            if(coordinate(mid,1,1)<=endpoint)lo=mid;else hi=mid;}
        int m=1;
        while(m<periods && coordinate(lo,m+1,1)<=endpoint)++m;
        const int day=int(endpoint-coordinate(lo,m,1))+1;
        check_day(p,endpoint,lo,m,day);
        expect(p,endpoint,3,std::to_string(lo));
    }
    for(int64_t bad:{min_day-1,max_day+1,INT64_MIN,INT64_MAX})invalid(p,bad);
    CHECK(!p->fields_from_jdn(p,j,nullptr) && !p->period_start(p,j,nullptr));
    CHECK(!p->add_years(p,j,1,nullptr) && !p->add_periods(p,j,1,nullptr));
    char out='x';size_t n=77;
    CHECK(!p->format(p,j,Part(0),&out,1,&n)&&!p->format(p,j,Part(6),&out,1,&n));
    CHECK(!p->format(p,j,Part(1),nullptr,1,&n)&&!p->format(p,j,Part(1),&out,0,&n));
    CHECK(out=='x' && n==77);
    int64_t result=77;
    CHECK(!model::encode(2024,0,1,result) && !model::encode(2024,periods+1,1,result));
    CHECK(!model::encode(2023,armenian?13:6,armenian?6:31,result) && result==77);
    std::ifstream languages("i18n/LINGUAS");int count=0;
    for (string s;languages>>s;){locale(p,s,s);++count;}
    CHECK(count==10);
    locale(p,"de","de_DE.UTF-8");locale(p,"fr","zz:fr-CA");locale(p,"ja","ja_JP.utf8");
    locale(p,"en_AU","C.UTF-8");locale(p,"ru","RU-ru");locale(p,"pt_BR","pt_BR.UTF-8");
    locale(p,"es","es_MX");locale(p,"it","it_IT");
    unsetenv("LANGUAGE");unsetenv("LC_ALL");unsetenv("LC_MESSAGES");
    setenv("LANG","de_DE.UTF-8",1);
    expect(p,2451545,2,armenian?"Aracʿ":"Januar");
    std::cout<<model::id<<" passed "<<days<<" dates, 1480 edge dates, "<<pairs<<" UTF-8 buffer pairs\n";
}
