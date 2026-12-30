# World Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The World Calendar proposal preserves twelve month names and repeats four identical quarters. Each quarter has thirteen complete weeks. Worldsday and the leap insertion stand outside the weekday sequence. The proposed first day of every quarter is Sunday.

Align the start with Gregorian 1 January and retain its leap predicate. Use 31, 30, 30 in each quarter. The regular start offsets inside a quarter are 0, 31 and 61. Insert Leapyear Day after the first 182 days in a leap year. Store it as special month 6 day 31. Store Worldsday after ordinary day 364 as special month 12 day 31. The inserted days retain their preceding month as period owner.

For inversion sum the actual period lengths up to M and add D−1. To compute the proposal’s weekday of a regular day remove all preceding extra days first, then take the remainder modulo seven. A special day has no proposed weekday. Navigation preserves the day coordinate where possible and clamps to the target period length.
