# Provider architecture

`src/model.hpp` owns this calendar’s arithmetic and range checks. The adapter in `src/provider.cpp` exports only the version 1 resource metadata and calendar provider entry points. Function tables and compiled text are immutable. No application state, file handle, heap allocation, or initialisation routine is required by the module.

The decoder establishes the valid domain before any subtraction. Navigation uses a signed serial period index and a floor quotient at year boundaries. It clamps the day to the destination period, then checks the finished date before committing a result. Navigation can lose excess days. Zero displacement preserves every representable input.

The formatter assembles a complete answer on the stack. A label occupies at most 64 UTF-8 bytes. The 96-byte scratch space allows a signed 64-bit year, day and punctuation. The caller must provide room for the final zero byte. On success the returned byte count excludes that terminator. Failures leave the caller’s buffers, lengths and fields unchanged.

World Calendar checks LANGUAGE, LC_ALL, LC_MESSAGES and LANG in that order using the optional host function getenv. A colon-separated preference list selects the first supported language. Regional forms such as de_DE.UTF-8 and fr-CA resolve by base language. The three English entries agree and Portuguese uses the Brazilian catalogue. The C and POSIX locales, an unresolved preference list and hosts without getenv use English.

`tools/verify.sh` checks the exported interface, import list and absence of required shared libraries. GCC uses stack protection with a private failure trap. The module is built without exceptions, RTTI or a C++ runtime link. Build and test executables run as ordinary hosted tools.
