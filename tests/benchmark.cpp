// SPDX-License-Identifier: GPL-3.0-or-later
#include "module.hpp"
#include "model.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <iomanip>
#include <vector>
using Timer=std::chrono::steady_clock;
enum class Task { fields,start,months,years,full,month };
struct Scenario {const char* name;Task task;const char* language;};
static constexpr Scenario cases[]={
    {"fields",Task::fields,"en_AU"}, {"start",Task::start,"en_AU"},
    {"periods",Task::months,"en_AU"}, {"years",Task::years,"en_AU"},
    {"full-en_AU",Task::full,"en_AU"}, {"full-de",Task::full,"de"},
    {"full-ja",Task::full,"ja"}, {"month-en_AU",Task::month,"en_AU"}
};
struct Run {uint64_t sum;double ns;};
Run run(const API* p,Task task,int count){
    Fields f{};char text[512];size_t n=0;
    int64_t dest=0;uint64_t sum=0;
    const bool language_ja=std::strcmp(std::getenv("LANGUAGE"),"ja")==0;
    auto start=Timer::now();
    for(int i=0;i<count;i++){
        // For Japanese full labels compare like-for-like ordinary dates only.
        // The old English Worldsday string was deliberately translated.
        const int64_t j=(task==Task::full && language_ja) ? 2451911 + (i*97)%364 : 2415021+(i*97)%146097;
        const int amount=i%27-13;
        bool ok=false;
        switch(task){
        case Task::fields: ok=p->fields_from_jdn(p,j,&f);
            sum+=uint64_t(f.year)+31*f.month+f.day+f.special;break;
        case Task::start: ok=p->period_start(p,j,&dest);sum+=dest;break;
        case Task::months: ok=p->add_periods(p,j,amount,&dest);sum+=dest;break;
        case Task::years: ok=p->add_years(p,j,amount,&dest);sum+=dest;break;
        default:
            ok=p->format(p,j,task==Task::full?Part(5):Part(2),text,sizeof(text),&n);
            if(ok && n)sum+=n+uint8_t(text[0])+uint8_t(text[n/2])+uint8_t(text[n-1]);
            else ok=false;
        }
        CHECK(ok);
    }
    double ns=std::chrono::duration<double,std::nano>(Timer::now()-start).count()/count;
    return {sum,ns};
}
int main(int argc,char**argv) {
    CHECK(argc==3);
    Module old(argv[1],model::id,model::name),fresh(argv[2],model::id,model::name);
    std::cout<<"task,original_ns,rewrite_ns,ratio\n"<<std::fixed<<std::setprecision(2);
    for(const auto& c:cases) {
        CHECK(!setenv("LANGUAGE",c.language,1));
        CHECK(run(old.p,c.task,4000).sum==run(fresh.p,c.task,4000).sum);
        constexpr int count=80000, rounds=11;
        std::array<double,rounds> a{},b{};
        for(int r=0;r<rounds;r++){
            Run x{},y{};
            if (r%2) {y=run(fresh.p,c.task,count);x=run(old.p,c.task,count);}
            else {x=run(old.p,c.task,count);y=run(fresh.p,c.task,count);}
            CHECK(x.sum==y.sum);a[r]=x.ns;b[r]=y.ns;
        }
        std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());
        std::cout<<c.name<<','<<a[rounds/2]<<','<<b[rounds/2]<<','<<a[rounds/2]/b[rounds/2]<<std::endl;
    }
}
