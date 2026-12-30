> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Implementation findings

The [previous version](https://github.com/Infiltrator-Projects/Calendar-World/tree/670b481e68ee61270458112883dcf643b9f5b045) carried a mixed-language engine, adapters and GLib formatting. Its deployed module needed GLib and libc. The new calendar uses dedicated integer arithmetic and caller-owned output. Both released date ranges and the public interface are preserved.

The language lookup now handles regional spellings and preference lists. The Italian, Japanese, Brazilian Portuguese and Russian labels for Worldsday have been translated. In Japanese a full date on Worldsday now reads “世界の日, 2024” for 2024.

The [model](MODEL.md) states the supported mathematical interpretation. The [tests](VALIDATION.md) establish conformance in the exercised cases. No historical authority or live desktop integration claim follows from these checks. The [previous audit](https://github.com/Infiltrator-Projects/Calendar-World/blob/670b481e68ee61270458112883dcf643b9f5b045/docs/FORENSIC-AUDIT.md) remains in Git history.
