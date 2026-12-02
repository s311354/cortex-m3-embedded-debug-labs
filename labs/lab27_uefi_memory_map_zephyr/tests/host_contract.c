#include "memory_map.h"
#include "efi_sim.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void normal_map(void) {
	struct efi_boot_services *bs = efi_sim_reset();
	struct memory_map map = {0};
	uint64_t bytes = 0;

	assert(get_memory_map(bs, &map) == EFI_SUCCESS);
	assert(map.desc_size > sizeof(struct efi_memory_descriptor));
	assert(get_available_memory(&map, &bytes) == EFI_SUCCESS && bytes == 4096);
	assert(get_memory_map(bs, &map) == EFI_INVALID_PARAMETER);
	assert(bs->FreePool(map.buffer) == EFI_SUCCESS && !efi_sim.live);
}

static void growing_map(void) {
	struct efi_boot_services *bs = efi_sim_reset();
	struct memory_map map = {0};
	uint64_t bytes = 0;
	efi_sim.grow = true;

	assert(get_memory_map(bs, &map) == EFI_SUCCESS);
	assert(efi_sim.allocations == 2 && efi_sim.frees == 1 && efi_sim.reads == 2);
	assert(get_available_memory(&map, &bytes) == EFI_SUCCESS && bytes == 36864);
	assert(bs->FreePool(map.buffer) == EFI_SUCCESS && efi_sim.frees == 2);
}

static void failures(void) {
	struct efi_boot_services *bs = efi_sim_reset();
	struct memory_map map = {0};
	efi_sim.fail_probe = true;
	assert(get_memory_map(bs, &map) == EFI_DEVICE_ERROR && !map.buffer);
	assert(efi_sim.allocations == 0);

	efi_sim_reset();
	efi_sim.fail_alloc = true;
	assert(get_memory_map(bs, &map) == EFI_OUT_OF_RESOURCES && !map.buffer);
	assert(!efi_sim.live);

	efi_sim_reset();
	efi_sim.fail_read = true;
	assert(get_memory_map(bs, &map) == EFI_DEVICE_ERROR && !map.buffer);
	assert(efi_sim.frees == 1 && !efi_sim.live);

	efi_sim_reset();
	efi_sim.always_too_small = true;
	assert(get_memory_map(bs, &map) == EFI_BUFFER_TOO_SMALL && !map.buffer);
	assert(efi_sim.allocations == MAP_MAX_ATTEMPTS && efi_sim.frees == MAP_MAX_ATTEMPTS);

	efi_sim_reset();
	efi_sim.malformed = true;
	assert(get_memory_map(bs, &map) == EFI_COMPROMISED_DATA && !map.buffer);
	assert(efi_sim.frees == 1 && !efi_sim.live);

	efi_sim_reset();
	efi_sim.fail_read = true;
	efi_sim.fail_free = true;
	assert(get_memory_map(bs, &map) == EFI_DEVICE_ERROR && map.buffer && efi_sim.live);

	efi_sim.fail_free = false;
	assert(bs->FreePool(map.buffer) == EFI_SUCCESS && !efi_sim.live);
}

static void descriptor_checks(void) {
	enum { STRIDE = sizeof(struct efi_memory_descriptor) + 9 };
	uint8_t buffer[STRIDE * 2];

	struct efi_memory_descriptor desc = {
		.Type = EfiReservedMemoryType,
		.NumberOfPages = 99
	};

	struct memory_map map = {
		buffer, sizeof(buffer), 0, STRIDE, 1
	};
	uint64_t bytes = 123;

	memset(buffer, 0, sizeof(buffer));
	memcpy(buffer, &desc, sizeof(desc));
	memcpy(buffer + STRIDE, &desc, sizeof(desc));
	assert(get_available_memory(&map, &bytes) == EFI_SUCCESS && bytes == 0);

	desc.Type = EfiConventionalMemory;
	desc.NumberOfPages = UINT64_MAX / EFI_PAGE_SIZE + 1;
	memcpy(buffer + STRIDE, &desc, sizeof(desc));
	assert(get_available_memory(&map, &bytes) == EFI_OUT_OF_RESOURCES && bytes == 0);

	desc.NumberOfPages = UINT64_MAX/ EFI_PAGE_SIZE;
	memcpy(buffer, &desc, sizeof(desc));
	desc.NumberOfPages = 1;
	memcpy(buffer + STRIDE, &desc, sizeof(desc));
	assert(get_available_memory(&map, &bytes) == EFI_OUT_OF_RESOURCES);

	map.size = 0;
	assert(get_available_memory(&map, &bytes) == EFI_SUCCESS && bytes == 0);

	map.size = sizeof(buffer) - 1;
	assert(get_available_memory(&map, &bytes) == EFI_INVALID_PARAMETER);

	map.size = sizeof(buffer);
	map.desc_version = 2;
	assert(get_available_memory(&map, &bytes) == EFI_INVALID_PARAMETER);

	map.desc_version = 1;
	map.desc_size = 0;
	assert(get_available_memory(&map, &bytes) == EFI_INVALID_PARAMETER);
}

int main(void) {
	normal_map(); puts("PASS normal map and descriptor stride");
	growing_map(); puts("PASS map growth and retry");
	failures(); puts("PASS firmware errors, bounded retry and cleanup");
	descriptor_checks(); puts("PASS descriptor validation and overflow");
	puts("LAB27 HOST PASS");

	return 0;
}
