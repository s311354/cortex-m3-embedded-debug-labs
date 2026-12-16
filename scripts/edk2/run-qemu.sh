#!/usr/bin/env bash
set -euo pipefail
qemu=$1
code=$2
vars=$3
build=$4
mode=$5
port=$6

# Fresh private NVARM
if [[ ! -f "$build/vars.fd" ]]; then
	cp "$vars" "$build/vars.fd"
fi

args=(-machine virt 
      -cpu cortex-a57 
      -accel tcg 
      -m 512M 
      -nographic 
      -nic none
      -drive "if=pflash,format=raw,unit=0,readonly=on,file=$code"
      -drive "if=pflash,format=raw,unit=1,file=$build/vars.fd"

      -drive "if=none,format=raw,id=esp,file=fat:rw:$build/esp"
      -device virtio-blk-pci,drive=esp,bootindex=1)


if [[ $mode == debug ]]; then
      args+=(-S -gdb "tcp:127.0.0.1:$port")
fi

exec "$qemu" "${args[@]}"
