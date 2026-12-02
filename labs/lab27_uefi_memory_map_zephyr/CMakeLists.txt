cmake_minimum_required(VERSION 3.20.0)

# Allow Zephyr to find this lab's local DT binding
list(APPEND DTS_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(lab27_uefi_memory_map_zephyr LANGUAGES C)

target_sources(app PRIVATE
	src/main.c
	src/memory_map.c
	src/efi_sim.c
)

target_include_directories(app PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
