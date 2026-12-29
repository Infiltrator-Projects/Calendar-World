// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <stdint.h>
#include <infiltratr/temporal_calendar.h>

namespace model {
using Date = InfiltratrTemporalCalendarFields;
inline constexpr char id[] = "world";
inline constexpr char name[] = "World Calendar";
inline constexpr int periods = 12;

// This reform aligns year boundaries with the proleptic Gregorian year.
// Shift by whole 400-year cycles so every division, including year zero
// and the whole negative domain, has a nonnegative dividend.
inline constexpr int64_t bias = 2147484000LL;
inline constexpr int64_t origin = 1721426 - (bias / 400) * 146097;
constexpr int64_t january(int64_t year) noexcept {
    const auto previous = year + bias - 1;
    return origin + previous * 365 + previous / 4 - previous / 100 + previous / 400;
}
inline constexpr int64_t first = january(INT32_MIN);
inline constexpr int64_t last = january(int64_t{INT32_MAX} + 1) - 1;
constexpr bool leap(int64_t y) noexcept {
    return y % 4 == 0 && (y % 100 != 0 || y % 400 == 0);
}
constexpr bool decode(int64_t jdn, Date& out) noexcept {
    if (jdn < first || jdn > last) return false;
    const auto days = jdn - origin;
    const auto era = days / 146097;
    const int cycle_day = static_cast<int>(days % 146097);
    // The last century and the last year of a leap cycle have an extra
    // day. Keep it in the preceding unit instead of inventing a fifth.
    const int century = cycle_day == 146096 ? 3 : cycle_day / 36524;
    const int century_day = cycle_day - 36524 * century;
    const int quad = century_day / 1461;
    const int quad_day = century_day % 1461;
    const int within = quad_day == 1460 ? 3 : quad_day / 365;
    const auto year = 400 * era - bias + 100 * century + 4 * quad + within + 1;
    int day = quad_day - within * 365;
    // 364 ordinary days in four equal quarters. The two intercalary
    // days have ABI coordinates but never occupy a regular weekday.
    if (day >= 182 && leap(year)) {
        if (day == 182) { out = {year, 6, 31, 0, true}; return true; }
        --day;
    }
    if (day == 364) { out = {year, 12, 31, 0, true}; return true; }
    const int quarter = day / 91, in_quarter = day % 91;
    const int part = (in_quarter >= 31) + (in_quarter >= 61);
    const int begin = part == 0 ? 0 : (part == 1 ? 31 : 61);
    out = {year, quarter * 3 + part + 1, in_quarter - begin + 1, 0, false};
    return true;
}

constexpr int length(int64_t y, int m) noexcept {
    return 30 + (m % 3 == 1 || m == 12 || (m == 6 && leap(y)));
}
constexpr bool encode(int64_t y, int m, int day, int64_t& out) noexcept {
    if (y < INT32_MIN || y > INT32_MAX || m < 1 || m > 12 ||
        day < 1 || day > length(y,m)) return false;
    constexpr int offset[] = {0,31,61};
    const int index = m - 1;
    out = january(y) + 91 * (index / 3) + offset[index % 3] +
          (m > 6 && leap(y)) + day - 1;
    return true;
}
constexpr bool move(int64_t year, int m, int d, int64_t& out) noexcept {
    const int limit = length(year,m);
    return encode(year,m,d > limit ? limit : d,out);
}
constexpr bool shift_period(const Date& date, int32_t amount, int64_t& out) noexcept {
    const int64_t serial = date.year * periods + date.month - 1 + amount;
    const int rem = static_cast<int>(serial % periods);
    return move(serial / periods - (rem < 0), rem + (rem < 0 ? periods : 0) + 1, date.day, out);
}
constexpr bool shift_year(const Date& date, int32_t amount, int64_t& out) noexcept {
    return move(date.year + amount, date.month, date.day, out);
}
constexpr char marker(const Date& date) noexcept {
    return date.special ? (date.month == 6 ? 'L' : 'W') : 0;
}
static_assert(january(1) == 1721426 && january(1970) == 2440588);
static_assert(first == -784350575245LL && last == 784354017364LL);
} // namespace model
