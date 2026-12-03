#ifndef LAB28_MEMORY_MAP_H
#define LAB28_MEMORY_MAP_H

#include "efi.h"

#define EFI_PAGE_SIZE UINT64_C(4096)
#define MAP_MAX_ATTEMPTS 3U
#define MAP_HEADROOM 128U

struct memory_map {
    void *buffer;
    uintptr_t size;
    uintptr_t key;
    uintptr_t desc_size;
    uint32_t desc_version;
};

/* map must be initialized to zero */
efi_status_t get_memory_map(struct efi_boot_services *bs, struct memory_map *map);

/* On success writes the total to bytes */
efi_status_t get_available_memory(const struct memory_map *map, uint64_t *bytes);

#endif
