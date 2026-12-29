# Embedded month and day names

The [source catalogues](https://github.com/Infiltrator-Projects/Calendar-World/tree/670b481e68ee61270458112883dcf643b9f5b045/i18n) originated with the provider’s extraction from Common 1.19.78. The current module owns the message data. The build reads the ten entries in LINGUAS and the ordered keys in names.txt.

The language lookup now handles regional spellings and preference lists. The Italian, Japanese, Brazilian Portuguese and Russian labels for Worldsday have been translated. In Japanese a full date on Worldsday now reads “世界の日, 2024” for 2024.

`tools/catalogue.cpp` accepts literal single-line UTF-8 message pairs. It rejects duplicate, missing, oversized and malformed labels. Repeated text and identical rows share storage. Only the generated lookup data enters the installed module.

World Calendar checks LANGUAGE, LC_ALL, LC_MESSAGES and LANG in that order using the optional host function getenv. A colon-separated preference list selects the first supported language. Regional forms such as de_DE.UTF-8 and fr-CA resolve by base language. The three English entries agree and Portuguese uses the Brazilian catalogue. The C and POSIX locales, an unresolved preference list and hosts without getenv use English.
