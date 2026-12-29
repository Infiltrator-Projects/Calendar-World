// SPDX-License-Identifier: GPL-3.0-or-later
#include "model.hpp"
#include "labels.hpp"

// The calendar ABI has no locale parameter. On a hosted system consult
// the existing process environment. No host symbol is required for loading.
// A freestanding host without getenv receives the English catalogue.
extern "C" char* getenv(const char*) noexcept __attribute__((weak,visibility("default")));

namespace {
using Api = InfiltratrTemporalCalendarProvider;
using Part = InfiltratrTemporalCalendarDatePart;
using model::Date;
constexpr auto day_part   = INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_DAY;
constexpr auto month_part = INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_MONTH;
constexpr auto year_part  = INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_YEAR;
constexpr auto full_part  = INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL;
static_assert(sizeof labels::offsets[0] / sizeof(unsigned short) ==
              14);

constexpr unsigned lower(char c) noexcept {
    return static_cast<unsigned char>(c >= 'A' && c <= 'Z' ? c + 32 : c);
}
constexpr bool separator(char c) noexcept {
    return c == 0 || c == '_' || c == '-' || c == '.' || c == '@' || c == ':';
}
int select_language(const char* s) noexcept {
    if (!s) return -1;
    while (*s) {
        if (lower(s[0]) == 'c' && separator(s[1])) return labels::fallback;
        if (s[1] && separator(s[2])) {
            const int row = labels::lookup(lower(s[0])*256 + lower(s[1]));
            if (row >= 0) return row;
        }
        const char* begin = s;
        while (*s && *s != ':') ++s;
        if (s-begin == 5 && lower(begin[0])=='p' && lower(begin[1])=='o' &&
            lower(begin[2])=='s' && lower(begin[3])=='i' && lower(begin[4])=='x')
            return labels::fallback;
        if (*s) ++s;
    }
    return -1;
}
unsigned language() noexcept {
    if constexpr (labels::count == 1) return 0;
    if (!getenv) return labels::fallback;
    int row = select_language(getenv("LANGUAGE"));
    if (row < 0) row = select_language(getenv("LC_ALL"));
    if (row < 0) row = select_language(getenv("LC_MESSAGES"));
    if (row < 0) row = select_language(getenv("LANG"));
    return row < 0 ? labels::fallback : static_cast<unsigned>(row);
}

// The catalogue compiler caps one label at 64 UTF-8 bytes. Even the full
// form adds at most 2 day digits, 2 spaces and a 20-byte signed year.
// Commit to the caller only when the entire answer including NUL fits.
struct Text {
    char data[96];
    size_t used = 0;
    void put(char c) noexcept { data[used++] = c; }
    void number(int64_t value) noexcept {
        uint64_t magnitude = static_cast<uint64_t>(value);
        if (value < 0) { put('-'); magnitude = 0u - magnitude; }
        const size_t start = used;
        do {
            put(static_cast<char>('0' + magnitude % 10));
            magnitude /= 10;
        } while (magnitude);
        for (size_t i = start, j = used - 1; i < j; ++i, --j) {
            const char first = data[i]; data[i] = data[j]; data[j] = first;
        }
    }
    void label(unsigned index) noexcept {
        const char* p = labels::pool + labels::offsets[language()][index];
        while (*p) put(*p++);
    }
};
bool fields(const Api*, int64_t jdn, Date* out) noexcept {
    return out && model::decode(jdn,*out);
}
bool format(const Api*, int64_t jdn, Part part, char* dst,
            size_t capacity, size_t* length) noexcept {
    Date date;
    if (!dst || !capacity || part < day_part || part > full_part ||
        !model::decode(jdn,date)) return false;
    Text text;
    const char marker = model::marker(date);
    if (part == day_part) {
        if (marker) text.put(marker);
        else text.number(date.day);
    } else if (part == month_part) {
        text.label(date.month - 1);
    } else if (part == year_part) {
        text.number(date.year);
    } else {
        if (marker) {
            text.label(marker == 'L' ? 12 : 13);
            text.put(',');
        } else {
            text.number(date.day);
            text.put(' ');
            text.label(date.month - 1);
        }
        text.put(' ');
        text.number(date.year);
    }
    if (text.used >= capacity) return false;
    for (size_t i=0; i<text.used; ++i) dst[i]=text.data[i];
    dst[text.used]='\0';
    if (length) *length=text.used;
    return true;
}
bool start(const Api*, int64_t jdn, int64_t* out) noexcept {
    Date date;
    if (!out || !model::decode(jdn,date)) return false;
    *out = jdn - (date.day - 1);
    return true;
}
template <auto move>
bool navigate(const Api*, int64_t jdn, int32_t amount, int64_t* out) noexcept {
    Date date;
    return out && model::decode(jdn,date) && move(date,amount,*out);
}
constexpr InfiltratrTemporalResourceMetadata metadata{
    sizeof(InfiltratrTemporalResourceMetadata), INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    INFILTRATR_TEMPORAL_RESOURCE_CALENDAR, model::id, model::name, false,false,false};
constexpr Api provider{sizeof(Api), INFILTRATR_TEMPORAL_CALENDAR_PROVIDER_ABI,
    model::id, fields, format, start, navigate<model::shift_period>, navigate<model::shift_year>};
} // namespace

extern "C" __attribute__((visibility("default")))
const InfiltratrTemporalResourceMetadata* infiltratr_temporal_resource_metadata_v1() noexcept {
    return &metadata;
}
extern "C" __attribute__((visibility("default")))
const Api* infiltratr_temporal_calendar_provider_v1() noexcept {
    return &provider;
}

// Keep stack protection in the freestanding link without importing libc.
extern "C" [[noreturn]] __attribute__((used,visibility("hidden")))
void __stack_chk_fail() noexcept { __builtin_trap(); }
