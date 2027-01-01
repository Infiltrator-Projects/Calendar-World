# World Calendar

The World Calendar proposal preserves twelve month names and repeats four identical quarters. Each quarter has thirteen complete weeks. Worldsday and the leap insertion stand outside the weekday sequence. The proposed first day of every quarter is Sunday.

The InfiltratorOS calendar resource `world` implements the rules in the [World Calendar manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=14) from page 14
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/World Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

This is a reform proposal. Historical dates were not automatically issued under it. Passing events through the interface must preserve their absolute order, including across days outside the proposed week.

## Installed files

The portable and native packages install `/System/Libraries/Calendars/World.so` and `/System/Resources/Manuals/Calendars/World.pdf`. The package identifier remains `calendar-world`.
