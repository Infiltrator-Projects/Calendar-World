# World Calendar

The model follows the World Calendar proposal. Its civil year starts on Gregorian 1 January, including the proleptic extension through year zero. It represents a proposed reform and makes no claim about historical adoption.

Each quarter has months of 31, 30 and 30 days. Its ordinary month starts are offsets 0, 31 and 61. Four quarters give 364 days. Gregorian leap years are multiples of 4, except centuries that are not multiples of 400. Leapyear Day comes after the first 182 ordinary days. Worldsday comes after all 364. These are special days in the public interface. Their numeric coordinates preserve navigation compatibility.

| Gregorian day | Display | Interface fields |
| --- | --- | --- |
| 30 June 2024 | 30 June 2024 | 6, 30 |
| 1 July 2024 | Leapyear Day, 2024 | 6, 31, special, L |
| 2 July 2024 | 1 July 2024 | 7, 1 |
| 31 December 2024 | Worldsday, 2024 | 12, 31, special, W |
| 1 January 2025 | 1 January 2025 | 1, 1 |

The interface accepts years −2,147,483,648 through 2,147,483,647. The corresponding day numbers range from −784,350,575,245 to 784,354,017,364 inclusive. A shift by whole 400-year cycles makes division nonnegative throughout that domain. Splitting each cycle of 146,097 days into centuries, groups of four and single years locates the year. A final leap day belongs to the last unit in its group. Once the special days have been handled, division by 91 gives the quarter.

Moving forward a year from Leapyear Day in 2024 yields 30 June 2025. Moving back then yields 30 June 2024 because the intermediate year has no Leapyear Day.

A Julian day number here identifies a whole civil day supplied by the caller. The host is responsible for turning a local instant into that day. The provider performs no clock or time zone conversion.

The [previous model](https://github.com/Infiltrator-Projects/Calendar-World/blob/670b481e68ee61270458112883dcf643b9f5b045/docs/MODEL.md) and the original reference and accuracy fixtures define the compatibility baseline. See the [project chronology notes](https://github.com/Infiltrator-Projects/Calendar/blob/main/docs/MODELS.md).
