#include "efi_sim.h"
#include <stddef.h>
#include <string.h>

#define STRIDE (sizeof(struct efi_memory_descriptor) + 8U)
#define POOL_SIZE 2048U

static union {
	uint64_t align;
	uint8_t bytes[POOL_SIZE];
} pool;

static uintptr_t capacity;
struct efi_sim_state efi_sim;

static efi_status_t allocate_pool(enum efi_memory_type type, uintptr_t size, void **buffer) {
	++efi_sim.allocations;

	if (type != EfiLoaderData || !buffer || !size) {
		return EFI_INVALID_PARAMETER;
	}

	if (efi_sim.live || efi_sim.fail_alloc || size > POOL_SIZE) {
		return EFI_OUT_OF_RESOURCES;
	}

	efi_sim.live = true;
	capacity = size;
	*buffer = pool.bytes;

	return EFI_SUCCESS;
}

static efi_status_t free_pool(void *buffer) {
	if (!efi_sim.live || buffer != pool.bytes) {
		return EFI_INVALID_PARAMETER;
	}

	if (efi_sim.fail_free) {
		return EFI_DEVICE_ERROR;
	}

	++efi_sim.frees;
	efi_sim.live = false;
	capacity = 0;

	return EFI_SUCCESS;
}

static efi_status_t get_map(uintptr_t *size, struct efi_memory_descriptor *map, uintptr_t *key, uintptr_t *stride, 
			   uint32_t *version) {
	unsigned int count = 2U;
	uintptr_t required;

	if (!size || !key || !stride || !version) {
		return EFI_INVALID_PARAMETER;
	}

	if (!map) {
		++efi_sim.queries;

		if (efi_sim.fail_probe) {
			return EFI_DEVICE_ERROR;
		}

		*size = count * STRIDE;
		return EFI_BUFFER_TOO_SMALL;
	}

	++efi_sim.reads;

	if (!efi_sim.live || (void *) map != pool.bytes || *size > capacity) {
		return EFI_INVALID_PARAMETER;
	}

	if (efi_sim.fail_read) {
		return EFI_DEVICE_ERROR;
	}

	if (efi_sim.grow) {
		count = 6U;
	}

	required = count * STRIDE;

	if (efi_sim.always_too_small) {
		*size += STRIDE;
		return EFI_BUFFER_TOO_SMALL;
	}

	if (*size < required) {
		*size = required;
		return EFI_BUFFER_TOO_SMALL;
	}

	memset(map, 0xA5, required);

	for (unsigned int i = 0; i < count; ++i) {
		struct efi_memory_descriptor desc = {0};
		desc.Type = (i % 2U == 0U) ? EfiConventionalMemory : EfiReservedMemoryType;
		desc.PhysicalStart = UINT64_C(0x100000) + i * UINT64_C(0x100000);
		desc.NumberOfPages = i + 1U;
		memcpy((uint8_t *)map + i * STRIDE, &desc, sizeof(desc));
	}

	*size = required;
	*key = efi_sim.allocations + efi_sim.frees;
	*stride = efi_sim.malformed ? 0U : STRIDE;
	*version = 1;

	return EFI_SUCCESS;
}

static struct efi_boot_services service = {
	.GetMemoryMap = get_map,
	.AllocatePool = allocate_pool,
	.FreePool = free_pool,
};

struct efi_boot_services *efi_sim_reset(void) {
	efi_sim = (struct efi_sim_state) {0};
	capacity = 0;
	return &service;
}
