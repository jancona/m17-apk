# shellcheck shell=sh
# platform.sh - the Docker platform for an Alpine architecture
# Sourced by the scripts that start containers.
#
# ARCH (aarch64, the default, or armhf) sets DOCKER_PLATFORM, the arguments
# for "docker run". armhf needs QEMU registered for 32-bit ARM (see the
# README); it emulates the Pi Zero W's CPU, so code built for a newer ARM
# by mistake fails here rather than on the Pi.
ARCH="${ARCH:-aarch64}"
# shellcheck disable=SC2034  # used by the scripts that source this
case "$ARCH" in
	aarch64) DOCKER_PLATFORM="--platform linux/arm64" ;;
	armhf) DOCKER_PLATFORM="--platform linux/arm/v6 -e QEMU_CPU=arm1176" ;;
	*) echo "ARCH must be aarch64 or armhf, not '$ARCH'" >&2; exit 2 ;;
esac
