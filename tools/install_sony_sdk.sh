#!/bin/sh
# Installs the Sony CLIE SDK headers into sdk/sony for building with prc-tools.
#
# Usage: tools/install_sony_sdk.sh [-f] <extracted-sdk-dir>
#   <extracted-sdk-dir>  any directory containing the SDK; the header tree is
#                        located by searching for SonyCLIE.h
#   -f                   replace an existing sdk/sony
#
# Copies the header tree (SonyCLIE.h, Libraries/, System/, ...) and converts
# CRLF line endings to LF: gcc 2.95 does not treat "\<CR><LF>" as a line
# continuation, which breaks every multi-line macro in the SDK.
set -e

usage() { echo "usage: $0 [-f] <extracted-sdk-dir>" >&2; exit 2; }

force=0
[ "$1" = "-f" ] && { force=1; shift; }
[ $# -eq 1 ] || usage
src=$1
[ -d "$src" ] || { echo "error: '$src' is not a directory" >&2; exit 1; }

repo=$(cd "$(dirname "$0")/.." && pwd)
dest="$repo/sdk/sony"

# Locate the header root (directory holding SonyCLIE.h); match case-insensitively
# since archives from Windows are not consistent about it.
hits=$(find "$src" -type f -iname 'SonyCLIE.h' 2>/dev/null)
count=$(printf '%s\n' "$hits" | grep -c . || true)
if [ "$count" -eq 0 ]; then
    echo "error: SonyCLIE.h not found under '$src' - is this the extracted Sony CLIE SDK?" >&2
    exit 1
elif [ "$count" -gt 1 ]; then
    echo "error: several copies of SonyCLIE.h found; pass the one SDK directory you want:" >&2
    printf '%s\n' "$hits" | sed 's/^/  /' >&2
    exit 1
fi
root=$(dirname "$hits")

# The Makefile expects these names (case-sensitive on Linux/Docker builds).
for f in SonyCLIE.h Libraries/SonyHRLib.h Libraries/SonySilkLib.h System/SonySystemPublic.h; do
    [ -f "$root/$f" ] || {
        echo "error: expected '$f' under '$root' (check file name case)" >&2
        exit 1
    }
done

if [ -e "$dest" ]; then
    [ $force -eq 1 ] || { echo "error: '$dest' already exists; use -f to replace it" >&2; exit 1; }
    rm -rf "$dest"
fi

# Copy only headers, keeping the directory structure.
mkdir -p "$dest"
(cd "$root" && find . -type f -iname '*.h') | while IFS= read -r f; do
    mkdir -p "$dest/$(dirname "$f")"
    cp "$root/$f" "$dest/$f"
done

# CRLF (and stray CR) -> LF.
find "$dest" -type f -name '*.h' -exec perl -pi -e 's/\r\n?/\n/g' {} +

n=$(find "$dest" -type f -name '*.h' | wc -l | tr -d ' ')
echo "Installed $n headers from $root into sdk/sony (line endings fixed)."

# Regenerate the trap table from the new headers.
if [ -f "$repo/tools/gen_sony_traps.pl" ]; then
    perl "$repo/tools/gen_sony_traps.pl" "$dest/Libraries/SonyHRLib.h" \
        "$dest/Libraries/SonySilkLib.h" > "$repo/sonytraps.h"
    echo "Regenerated sonytraps.h."
fi
