#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Optional authoring tools only. Runtime builds ship the reviewed PDF.
set -euo pipefail
cd "$(dirname "$0")/.."
export LC_ALL=C.UTF-8 SOURCE_DATE_EPOCH=1798502400
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
mkdir -p "$work/fonts" "$work/cache" build
grep -oE '>[^<>]+</text>' docs/GUIDE.svg |sed -e 's/^>//' -e 's@</text>$@@' > "$work/labels"
for style in Book Bold;do
  face=$(fc-match -f '%{file}' "DejaVu Sans:style=$style")
  pyftsubset "$face" --text-file="$work/labels" --output-file="$work/fonts/$style.ttf" \
    --layout-features='' --no-hinting --desubroutinize --no-glyph-names --no-recalc-timestamp
done
printf '<fontconfig><dir>%s/fonts</dir><cachedir>%s/cache</cachedir></fontconfig>\n' "$work" "$work" > "$work/fonts.conf"
FONTCONFIG_FILE="$work/fonts.conf" inkscape docs/GUIDE.svg --export-area-page --export-filename="$work/base.pdf"
qpdf "$work/base.pdf" --deterministic-id --object-streams=generate --recompress-flate --compression-level=9 build/GUIDE.pdf
qpdf --check build/GUIDE.pdf
pdftotext -layout build/GUIDE.pdf "$work/page.txt"
if grep -F -e '�' -e '??' "$work/page.txt";then exit 1;fi
if grep -q Armenian VERSION Makefile;then
    while IFS= read -r label;do grep -Fq "$label" "$work/page.txt";done <i18n/names.txt
else
    grep -Fq 'Leapyear Day' "$work/page.txt"
    grep -Fq 'Worldsday' "$work/page.txt"
fi
echo 'build/GUIDE.pdf is the single-page illustration. Keep the full manual in docs/GUIDE.pdf.'
