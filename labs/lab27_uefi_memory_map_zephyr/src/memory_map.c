#include "memory_map.h"
#include <stddef.h>
#include <string.h>

/* Validate the returned descriptor format before walking the map */
static int valid_map(const struct memory_map *map)
{
	return map && map->buffer &&
	    	map->desc_size >= sizeof(struct efi_memory_descriptor) &&
	       	map->size % map->desc_size == 0U && map->desc_version == 1U;	
}

efi_status_t get_memory_map(struct efi_boot_services *bs, struct memory_map *map) {
	uintptr_t required = 0, key = 0, stride = 0;
	uint32_t version = 0;
	efi_status_t status;

	if (!bs || !map || map->buffer || !bs->GetMemoryMap || !bs->AllocatePool || !bs->FreePool) {
		return EFI_INVALID_PARAMETER;
	}

	*map = (struct memory_map) {0};

	status = bs->GetMemoryMap(&required, NULL, &key, &stride, &version);

	if (status != EFI_BUFFER_TOO_SMALL) {
		return status == EFI_SUCCESS ? EFI_COMPROMISED_DATA : status;
	}

	for (unsigned int i = 0; i < MAP_MAX_ATTEMPTS; ++i) {
		void *buffer = NULL;
		uintptr_t size, capacity;
		struct memory_map snapshot;

		if (required > UINTPTR_MAX - MAP_HEADROOM) {
			return EFI_OUT_OF_RESOURCES;
		}
		
		capacity = required + MAP_HEADROOM;
		size = capacity;
		status = bs->AllocatePool(EfiLoaderData, capacity, &buffer);

		if (status != EFI_SUCCESS) {
			return status;
		}

		if (!buffer) {
			return EFI_COMPROMISED_DATA;
		}

		status = bs->GetMemoryMap(&size, buffer, &key, &stride, &version);
		snapshot = (struct memory_map) {buffer, size, key, stride, version};

		if (status == EFI_SUCCESS && size <= capacity && valid_map(&snapshot)) {
			*map = snapshot;
			return EFI_SUCCESS;
		}

		if (status == EFI_SUCCESS) {
			status = EFI_COMPROMISED_DATA;
		}

		efi_status_t cleanup = bs->FreePool(buffer);

		if (cleanup != EFI_SUCCESS) {
			/* Keep ownership visible */
			map->buffer = buffer;
			return cleanup;
		}

		if (status != EFI_BUFFER_TOO_SMALL) {
			return status;
		}

		required = size;
	}

	return EFI_BUFFER_TOO_SMALL;
}

efi_status_t get_available_memory(const struct memory_map *map, uint64_t *bytes) {
	uint64_t total = 0;

	if (!bytes || !valid_map(map)) {
		return EFI_INVALID_PARAMETER;
	}

	for (uintptr_t offset = 0; offset < map->size; offset += map->desc_size) {
		struct efi_memory_descriptor desc;

		/* Byte stride*/
		memcpy(&desc, (const uint8_t *)map->buffer + offset, sizeof(desc));

		if (desc.Type == EfiConventionalMemory) {
			if (desc.NumberOfPages > (UINT64_MAX - total) / EFI_PAGE_SIZE) {
				return EFI_OUT_OF_RESOURCES;
			}

			total += desc.NumberOfPages * EFI_PAGE_SIZE;
		}
	}

	*bytes = total;

	return EFI_SUCCESS;
}
