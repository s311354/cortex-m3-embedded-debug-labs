cmake_minimum_required(VERSION 3.20.0)

# Allow Zephyr to find this lab's local DT binding
list(APPEND DTS_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(lab27_ethernet_mac_filter_zephyr LANGUAGES C)

# Override QEMU networking to avoid SLIP socket requirement
# This lab uses synthetic Ethernet frames and doesn't need external network I/O
set_property(GLOBAL PROPERTY QEMU_EXTRA_FLAGS "-net none")

target_sources(app PRIVATE
	src/main.c
	src/mac_filter.c
)

target_include_directories(app PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
