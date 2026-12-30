// SPDX-License-Identifier: GPL-3.0-or-later
// This exercises the private inverse that is absent from the public ABI.
// Independent civil-date expectations remain in the external contract test.
#include "model.hpp"
#include <cstdio>

static bool invert(int64_t jdn) {
    model::Date date{};
    int64_t back=0;
    if (model::decode(jdn,date) &&
        model::encode(date.year,date.month,date.day,back) && back==jdn) return true;
    std::fprintf(stderr,"Failed to invert day %lld\n",static_cast<long long>(jdn));
    return false;
}

int main() {
    constexpr int64_t start=2451545;
    constexpr int span=146097;
    for (int i=0;i<span;++i) if (!invert(start+i)) return 1;
    for (int i=0;i<740;++i)
        if (!invert(model::first+i) || !invert(model::last-i)) return 1;
    model::Date fields{};
    if (model::decode(model::first-1,fields) || model::decode(model::last+1,fields)) return 1;
    int64_t back=81;
    if (model::encode(2024,0,1,back) || model::encode(2024,model::periods+1,1,back)
        || model::encode(2024,1,0,back) || model::encode(2023,6,31,back) || back!=81) {
        std::fputs("Invalid fields must leave the result untouched\n",stderr);
        return 1;
    }
    std::printf("Inverted %d days and both limits of the date range\n",span+1480);
}
