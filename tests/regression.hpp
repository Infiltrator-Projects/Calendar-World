// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
namespace observations {
struct Date { I j; bool ok; I year; int month, day, aux; bool special; };
struct Move { I j; int action, amount; bool ok; I target; };
struct Label { const char *language; I j; int part; const char *expected; };
}
void wide_domain(const API *p) {
    constexpr bool arm=false;
    constexpr int total=arm?13:12;
    using Wide=__int128_t;
    const auto start=[](I y,int m) -> Wide {
        I k=y-1;
        if constexpr(arm) return 1922868+Wide(k)*365+(m-1)*30;
        auto count=[&](int q){return k/q-(k%q<0);};
        Wide jan=1721426+Wide(k)*365+count(4)-count(100)+count(400);
        int months=m-1;
        return jan+30*months+(months+2)/3+(m>6 && y%4==0 && (y%100!=0 || y%400==0));
    };
    const auto length=[&](I y,int m){
        return int((m==total?start(y+1,1):start(y,m+1))-start(y,m));
    };
    const auto inspect=[&](I j,I y,int m,int d) {
        bool off=arm ? m==13 : (d==31 && m%6==0);
        compare(p,j,{y,m,d,0,off});
        I result=0;
        REQUIRE(p->period_start(p,j,&result) && result==j-(d-1));
        for(int delta : {INT32_MIN,-25,-1,0,1,25,INT32_MAX}) {
            if(d!=1 && !off && (delta < -1 || delta>1)) continue;
            for(bool annual : {true,false}) {
                I serial=I(m)-1+(annual?I(delta)*total:delta);
                int month=int((serial%total+total)%total)+1;
                I year=y+(serial-month+1)/total;
                Wide pos=start(year,month)+std::min(d,length(year,month))-1;
                bool ok=pos>=low && pos<=high;
                result=123;
                REQUIRE((annual?p->add_years:p->add_periods)(p,j,delta,&result)==ok);
                REQUIRE(result==(ok?pos:123));
            }
        }
    };
    I first=arm?-199:2000;
    for(I y=first;y<first+400;++y) for(int m=1;m<=total;++m)
        for(int d=1;d<=length(y,m);++d) inspect(I(start(y,m)+d-1),y,m,d);
    for(int k=0;k<740;++k) for(I j : {low+k,high-k}) {
        I a=-30000000000000000LL,b=-a;
        while(b-a>1) {
            I middle=a+(b-a)/2;
            if(start(middle,1)>j) b=middle; else a=middle;
        }
        int m=total;
        while(m>1 && start(a,m)>j) --m;
        inspect(j,a,m,int(j-start(a,m)+1));
        REQUIRE(label(p,j,3)==std::to_string(a));
    }
    auto catalogue=[&](std::string key,std::string locale){
        std::ifstream file("i18n/"+key+".po");
        std::vector<std::string> words;
        for(std::string line;std::getline(file,line);)
            if(line.starts_with("msgstr \"") && line.size()>9) words.push_back(line.substr(8,line.size()-9));
        REQUIRE(words.size()==(arm?13u:14u));
        REQUIRE(!setenv("LANGUAGE",locale.c_str(),1));
        for(int m=1;m<=total;++m) for(int d : {1,length(2024,m)}) {
            I j=I(start(2024,m)+d-1);
            bool off=!arm && m%6==0 && d==31;
            std::string num=off?(m==6?"L":"W"):std::to_string(d);
            std::string full=off?words[11+m/6]+", 2024":num+" "+words[m-1]+" 2024";
            REQUIRE(label(p,j,1)==num && label(p,j,2)==words[m-1]);
            REQUIRE(label(p,j,3)=="2024" && label(p,j,4)==full && label(p,j,5)==full);
        }
    };
    std::ifstream file("i18n/LINGUAS");
    int count=0;
    for(std::string key;file>>key;++count) catalogue(key,key);
    REQUIRE(count==10);
    catalogue("de","de_DE.UTF-8"); catalogue("fr","zz:fr-CA");
    catalogue("ja","ja_JP.utf8"); catalogue("en_AU","C.UTF-8");
    catalogue("ru","RU-ru"); catalogue("pt_BR","pt_BR.UTF-8");
    catalogue("es","es_MX"); catalogue("it","it_IT");
    unsetenv("LANGUAGE");unsetenv("LC_ALL");unsetenv("LC_MESSAGES");
    REQUIRE(!setenv("LANG","de_DE.UTF-8",1));
    REQUIRE(label(p,2451545,2)==(arm?"Aracʿ":"Januar"));
    REQUIRE(!setenv("LANGUAGE","en",1));
}
void regression(const API *p) {
    using namespace observations;
    static constexpr Date dates[] = {
        {2408761, true, 1882, 11, 11, 0, false},
        {2408762, true, 1882, 11, 12, 0, false},
        {2440588, true, 1970, 1, 1, 0, false},
        {2451545, true, 2000, 1, 1, 0, false},
        {2460311, true, 2024, 1, 1, 0, false},
        {2518000, true, 2181, 12, 12, 0, false},
        {2518001, true, 2181, 12, 13, 0, false},
        {260090, true, -4000, 1, 1, 0, false},
        {594571, true, -3085, 10, 12, 0, false},
        {1244983, true, -1304, 7, 17, 0, false},
        {1721269, true, 0, 7, 27, 0, false},
        {2073154, true, 964, 1, 1, 0, false},
        {2337169, true, 1686, 11, 6, 0, false},
        {2415084, true, 1900, 3, 3, 0, false},
        {2416293, true, 1903, 6, 26, 0, false},
        {2417556, true, 1906, 12, 11, 0, false},
        {2418189, true, 1908, 9, 4, 0, false},
        {2419449, true, 1912, 2, 16, 0, false},
        {2420712, true, 1915, 8, 1, 0, false},
        {2421975, true, 1919, 1, 16, 0, false},
        {2422608, true, 1920, 10, 10, 0, false},
        {2423871, true, 1924, 3, 25, 0, false},
        {2425131, true, 1927, 9, 7, 0, false},
        {2426391, true, 1931, 2, 18, 0, false},
        {2427021, true, 1932, 11, 9, 0, false},
        {2428278, true, 1936, 4, 19, 0, false},
        {2429541, true, 1939, 10, 4, 0, false},
        {2430801, true, 1943, 3, 15, 0, false},
        {2431431, true, 1944, 12, 6, 0, false},
        {2432694, true, 1948, 5, 21, 0, false},
        {2433957, true, 1951, 11, 6, 0, false},
        {2435220, true, 1955, 4, 21, 0, false},
        {2435853, true, 1957, 1, 14, 0, false},
        {2437116, true, 1960, 6, 30, 0, false},
        {2438373, true, 1963, 12, 9, 0, false},
        {2439636, true, 1967, 5, 23, 0, false},
        {2440896, true, 1970, 11, 5, 0, false},
        {2441526, true, 1972, 7, 26, 0, false},
        {2442789, true, 1976, 1, 11, 0, false},
        {2444049, true, 1979, 6, 23, 0, false},
        {2445309, true, 1982, 12, 5, 0, false},
        {2445939, true, 1984, 8, 25, 0, false},
        {2447202, true, 1988, 2, 10, 0, false},
        {2448465, true, 1991, 7, 26, 0, false},
        {2449725, true, 1995, 1, 7, 0, false},
        {2450349, true, 1996, 9, 22, 0, false},
        {2451323, true, 1999, 5, 22, 0, false},
        {2451744, true, 2000, 7, 17, 0, false},
        {2452165, true, 2001, 9, 12, 0, false},
        {2452578, true, 2002, 10, 30, 0, false},
        {2453838, true, 2006, 4, 11, 0, false},
        {2455101, true, 2009, 9, 26, 0, false},
        {2456361, true, 2013, 3, 7, 0, false},
        {2456994, true, 2014, 12, 2, 0, false},
        {2458257, true, 2018, 5, 16, 0, false},
        {2459517, true, 2021, 10, 29, 0, false},
        {2460780, true, 2025, 4, 13, 0, false},
        {2461410, true, 2027, 1, 4, 0, false},
        {2462670, true, 2030, 6, 16, 0, false},
        {2463933, true, 2033, 12, 1, 0, false},
        {2465193, true, 2037, 5, 12, 0, false},
        {2466456, true, 2040, 10, 28, 0, false},
        {2467083, true, 2042, 7, 16, 0, false},
        {2468343, true, 2045, 12, 28, 0, false},
        {2469603, true, 2049, 6, 9, 0, false},
        {2470863, true, 2052, 11, 21, 0, false},
        {2471496, true, 2054, 8, 15, 0, false},
        {2472759, true, 2058, 1, 30, 0, false},
        {2474007, true, 2061, 6, 30, 0, false},
        {2475267, true, 2064, 12, 12, 0, false},
        {2475900, true, 2066, 9, 6, 0, false},
        {2477160, true, 2070, 2, 17, 0, false},
        {2478423, true, 2073, 8, 2, 0, false},
        {2479686, true, 2077, 1, 17, 0, false},
        {2480313, true, 2078, 10, 6, 0, false},
        {2481576, true, 2082, 3, 20, 0, false},
        {2482839, true, 2085, 9, 5, 0, false},
        {2484102, true, 2089, 2, 19, 0, false},
        {2484732, true, 2090, 11, 11, 0, false},
        {2485992, true, 2094, 4, 23, 0, false},
        {2487255, true, 2097, 10, 8, 0, false},
        {2494723, true, 2118, 3, 19, 0, false},
        {2742006, true, 2795, 4, 3, 0, false},
        {3236475, true, 4149, 1, 24, 0, false},
        {3949153, true, 6100, 4, 23, 0, false},
        {4678466, true, 8097, 2, 6, 0, false},
        {5373481, true, 9999, 12, 28, 0, false},
    };
    static constexpr Move moves[] = {
        {2408761, 0, 0, true, 2408751},
        {2408761, 1, -25, true, 2408000},
        {2408761, 1, -1, true, 2408730},
        {2408761, 1, 0, true, 2408761},
        {2408761, 1, 1, true, 2408791},
        {2408761, 1, 25, true, 2409522},
        {2408761, 2, -25, true, 2399630},
        {2408761, 2, -1, true, 2408396},
        {2408761, 2, 0, true, 2408761},
        {2408761, 2, 1, true, 2409126},
        {2408761, 2, 25, true, 2417891},
        {2408762, 0, 0, true, 2408751},
        {2408762, 1, -25, true, 2408001},
        {2408762, 1, -1, true, 2408731},
        {2408762, 1, 0, true, 2408762},
        {2408762, 1, 1, true, 2408792},
        {2408762, 1, 25, true, 2409523},
        {2408762, 2, -25, true, 2399631},
        {2408762, 2, -1, true, 2408397},
        {2408762, 2, 0, true, 2408762},
        {2408762, 2, 1, true, 2409127},
        {2408762, 2, 25, true, 2417892},
        {2440588, 0, 0, true, 2440588},
        {2440588, 1, -25, true, 2439826},
        {2440588, 1, -1, true, 2440557},
        {2440588, 1, 0, true, 2440588},
        {2440588, 1, 1, true, 2440619},
        {2440588, 1, 25, true, 2441349},
        {2440588, 2, -25, true, 2431457},
        {2440588, 2, -1, true, 2440223},
        {2440588, 2, 0, true, 2440588},
        {2440588, 2, 1, true, 2440953},
        {2440588, 2, 25, true, 2449719},
        {2451545, 0, 0, true, 2451545},
        {2451545, 1, -25, true, 2450784},
        {2451545, 1, -1, true, 2451514},
        {2451545, 1, 0, true, 2451545},
        {2451545, 1, 1, true, 2451576},
        {2451545, 1, 25, true, 2452307},
        {2451545, 2, -25, true, 2442414},
        {2451545, 2, -1, true, 2451180},
        {2451545, 2, 0, true, 2451545},
        {2451545, 2, 1, true, 2451911},
        {2451545, 2, 25, true, 2460677},
        {2460311, 0, 0, true, 2460311},
        {2460311, 1, -25, true, 2459550},
        {2460311, 1, -1, true, 2460280},
        {2460311, 1, 0, true, 2460311},
        {2460311, 1, 1, true, 2460342},
        {2460311, 1, 25, true, 2461073},
        {2460311, 2, -25, true, 2451180},
        {2460311, 2, -1, true, 2459946},
        {2460311, 2, 0, true, 2460311},
        {2460311, 2, 1, true, 2460677},
        {2460311, 2, 25, true, 2469443},
        {2518000, 0, 0, true, 2517989},
        {2518000, 1, -25, true, 2517239},
        {2518000, 1, -1, true, 2517970},
        {2518000, 1, 0, true, 2518000},
        {2518000, 1, 1, true, 2518031},
        {2518000, 1, 25, true, 2518761},
        {2518000, 2, -25, true, 2508869},
        {2518000, 2, -1, true, 2517635},
        {2518000, 2, 0, true, 2518000},
        {2518000, 2, 1, true, 2518365},
        {2518000, 2, 25, true, 2527130},
        {2518001, 0, 0, true, 2517989},
        {2518001, 1, -25, true, 2517240},
        {2518001, 1, -1, true, 2517971},
        {2518001, 1, 0, true, 2518001},
        {2518001, 1, 1, true, 2518032},
        {2518001, 1, 25, true, 2518762},
        {2518001, 2, -25, true, 2508870},
        {2518001, 2, -1, true, 2517636},
        {2518001, 2, 0, true, 2518001},
        {2518001, 2, 1, true, 2518366},
        {2518001, 2, 25, true, 2527131},
        {2460311, 1, -1, true, 2460280},
        {2460345, 0, 0, true, 2460342},
        {2460379, 2, 1, true, 2460745},
        {2460430, 1, 1, true, 2460461},
        {2460464, 2, 1, true, 2460830},
        {2460515, 1, 1, true, 2460546},
        {2460549, 2, -1, true, 2460183},
        {2460600, 1, -1, true, 2460570},
        {2460634, 2, -1, true, 2460268},
        {2460685, 1, -1, true, 2460654},
        {2460719, 0, 0, true, 2460708},
        {2460753, 2, 1, true, 2461118},
        {2460804, 0, 0, true, 2460799},
        {2460838, 2, 1, true, 2461203},
        {2460889, 1, 1, true, 2460919},
        {2460923, 2, -1, true, 2460558},
        {2460974, 1, 1, true, 2461005},
        {2461008, 2, -1, true, 2460643},
        {2461059, 1, -1, true, 2461028},
        {2461093, 0, 0, true, 2461073},
        {2461144, 1, -1, true, 2461114},
        {2461178, 0, 0, true, 2461164},
        {2461212, 2, 1, true, 2461577},
        {2461263, 1, 1, true, 2461293},
        {2461297, 2, 1, true, 2461662},
        {2461348, 1, 1, true, 2461378},
        {2461382, 2, -1, true, 2461017},
        {2461433, 1, -1, true, 2461402},
        {2461467, 2, -1, true, 2461102},
        {2461518, 1, -1, true, 2461488},
        {2461552, 0, 0, true, 2461529},
        {2461586, 2, 1, true, 2461951},
        {2461637, 0, 0, true, 2461620},
        {2461671, 2, 1, true, 2462037},
        {2461722, 1, 1, true, 2461752},
        {2461756, 2, 1, true, 2462122},
    };
    for (const auto &r : dates) {
        context=r.j;
        F f{12345,12,23,4,true};
        REQUIRE(p->fields_from_jdn(p,r.j,&f)==r.ok);
        REQUIRE(f.year==r.year && f.month==r.month && f.day==r.day);
        REQUIRE(f.auxiliary==r.aux && f.special==r.special);
    }
    for (const auto &r : moves) {
        context=r.j;
        I target=1234567890;
        bool ok = r.action==0 ? p->period_start(p,r.j,&target)
            : (r.action==1 ? p->add_periods : p->add_years)(p,r.j,r.amount,&target);
        REQUIRE(ok==r.ok && target==r.target);
    }
    for (auto move : {p->add_periods,p->add_years}) {
        I answer=882;
        REQUIRE(!move(p,low,INT32_MIN,&answer) && answer==882);
        REQUIRE(!move(p,high,INT32_MAX,&answer) && answer==882);
        REQUIRE(!move(p,2451545,1,nullptr));
    }
    char mark='?';
    size_t bytes=97;
    REQUIRE(!p->format(p,2451545,Part(0),&mark,1,&bytes));
    REQUIRE(!p->format(p,2451545,Part(2),&mark,0,&bytes));
    REQUIRE(!p->format(p,2451545,Part(1),nullptr,512,&bytes));
    REQUIRE(!p->format(p,2451545,Part(6),&mark,1,&bytes));
    REQUIRE(bytes==97 && mark=='?');
    wide_domain(p);
    std::puts("Matched 200 fixed cases and calendar boundary checks");
}
