# Building packages

Run `make deb` to create a portable amd64 package in `dist/`. Run `make native-deb` to build for this CPU with two-pass profile-guided optimisation. The native version adds `+native1`. These targets only build packages. Git checkouts must be clean. Prepared archives use SOURCE-REVISION and SOURCE-EPOCH for package metadata.

To exercise the local installer without installing anything, run the following from the repository root.

```sh
bash packaging/installer/build.sh install --build-only --profile aggressive --output "$PWD/build/native-packages"
bash packaging/installer/check-upgrade.sh dist/*_amd64.deb
bash tools/lifecycle.sh dist/*_amd64.deb build/native-packages/*.deb
```

Use a single portable package in dist for this sequence. Both upgrade checks use temporary dpkg roots. On unprivileged hosts, dpkg-statoverride maps only the test paths to the current user inside those roots. The package checker verifies root ownership in the original archive. The package replaces its own files from `infiltrator-calendar-resources`. The validation checks ownership, the flat documentation location, SHA-256, permissions, the exact stripped module, the absence of dependencies and the absence of maintainer scripts.

From a complete Git checkout, `make release` builds two local files in an empty dist directory. The additional shell installer fetches the exact provider and Common commits. It requires those commits to be reachable. The normal installation path can provision missing compiler tools and invokes dpkg. The offline source snapshot supports the local build-only route above.

## Guide maintenance

GUIDE.json records the facts and GUIDE.svg contains the editable page. Update both when the model changes. `bash docs/render-guide.sh` creates build/GUIDE.pdf with Inkscape, Fontconfig, DejaVu Sans, pyftsubset, qpdf and pdftotext. Review the rendered page and copy it to docs/GUIDE.pdf. Normal builds use the reviewed file. After an intentional source or input change, run `bash tools/refresh.sh` and review the changed hashes before running the tests.
