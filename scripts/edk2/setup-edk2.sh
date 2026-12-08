#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "$0")/../.." && pwd)
edk2=${EDK2_DIR:-$root/.edk2}

tag=edk2-stable202511

if [[ ! -e "$edk2" ]]; then
	git clone --branch "$tag" https://github.com/tianocore/edk2.git "$edk2"
else
	git -C "$edk2" rev-parse --is-inside-work-tree >/dev/null
	if [[ $(git -C "$edk2" rev-parse HEAD)  != $(git -C "$edk2" rev-parse "$tag^{commit}") ]]; then
		echo "Exiting checkout does not match $tag; use a separate EDK2_DIR." >&2
		exit 1
	fi

fi

git -C "$edk2" submodule update --init
make -C "$edk2/BaseTools" -j"$(nproc)"
git -C "$edk2" rev-parse HEAD



