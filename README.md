# World Calendar

InfiltratorOS calendar provider `world` · 1.0.14 · C++20

The World Calendar proposal divides each year into four equal quarters of thirteen weeks. Worldsday follows December and Leapyear Day follows June in Gregorian leap years. These two days stand outside the weekly cycle.

The provider converts an integer Julian day number into display fields and labels. It also locates a period start and moves by periods or years. Switching calendars leaves stored instants and event order unchanged.

## Build and test

Use Linux, GNU Make, GCC with C++20 support, Bash and binutils. A Git checkout uses the pinned Common submodule for interface headers and test utilities. A prepared source snapshot includes those inputs for offline work. No GLib, ICU or gettext runtime is required.

```sh
make -j2
make check
make sanitise
make deb
```

The portable amd64 package contains exactly two files.

- `/System/Resources/Calendars/World Calendar.so`
- `/System/Resources/Documentation/Calendar-World.pdf`

The illustrated [reading guide](docs/GUIDE.pdf) gives examples. See the [date model](docs/MODEL.md), [implementation](docs/ARCHITECTURE.md), [validation](docs/VALIDATION.md), [packaging](docs/PACKAGING.md) and [source record](SOURCE.md).
