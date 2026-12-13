#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export PATH="$VITASDK/bin:$PATH"
export VITADEPS="$PWD/libs"
sha256sum --check SHA256SUMS
mkdir -p "$VITADEPS"
for p in curl-mbedtls mbedtls libwebp zstd; do
    tar xf "dl/$p.tar.xz" -C "$VITADEPS"
done
bash ffbuild.sh
bash sfvita/build.sh
