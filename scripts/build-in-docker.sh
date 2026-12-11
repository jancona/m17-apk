#!/bin/sh
# build-in-docker.sh - run scripts/build.sh in an Alpine container
# Usage: [ARCH=armhf] scripts/build-in-docker.sh OUTPUT_DIR [PACKAGE...]
# ARCH is aarch64 unless set.
set -eu
REPO_DIR=$(cd "$(dirname "$0")/.." && pwd)
. "$REPO_DIR/scripts/platform.sh"
OUT="${1:?usage: build-in-docker.sh OUTPUT_DIR [PACKAGE...]}"
shift
mkdir -p "$OUT"
OUT=$(cd "$OUT" && pwd)
# shellcheck disable=SC2086  # several arguments
exec docker run --rm $DOCKER_PLATFORM \
	-v "$REPO_DIR":/repo:ro -v "$OUT":/out \
	${ABUILD_PRIVATE_KEY:+-e ABUILD_PRIVATE_KEY} \
	"alpine:${ALPINE_VERSION:-3.23}" sh /repo/scripts/build.sh /out "$@"
