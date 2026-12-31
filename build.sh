#!/bin/sh
# Build mouse_jiggler.uf2 inside Docker. Nothing is installed on the host.
set -eu
cd "$(dirname "$0")"
mkdir -p out
docker build -t mouse-jiggler-build .
docker run --rm \
    --user "$(id -u):$(id -g)" \
    -v "$PWD:/src:ro" \
    -v "$PWD/out:/out" \
    mouse-jiggler-build
echo "Done: out/mouse_jiggler.uf2"
