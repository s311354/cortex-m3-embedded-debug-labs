#!/usr/bin/env bash
set -eo pipefail
edk2=$(realpath "$1")
root=$(realpath "$2")
dsc=$3
tag=$4
mode=$5
prefix=$6
out=$7
name=$8
output_dir=$9


cd "$edk2"
export WORKSPACE="$(pwd)"
unset EDK_TOOLS_PATH
export PACKAGES_PATH="$root"
export GCC_AARCH64_PREFIX="$prefix"
export GCC5_AARCH64_PREFIX="$prefix"

#edksetup.sh is not designed for nounset
set --
source edksetup.sh
build -a AARCH64 -t "$tag" -b "$mode" -p "$dsc"

image="$edk2/$output_dir/${mode}_${tag}/AARCH64/$name.efi"
test -f "$image"

mkdir -p "$(dirname "$out")"

cp "$image" "$out"
echo "UEFI application: $out"
