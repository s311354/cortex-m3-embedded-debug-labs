#ifndef LAB27_EFI_H
#define LAB27_EFI_H

#include <stdint.h>
#include <limits.h>

/* Source-compatible subset of Zephyr arch/x86/zefi/efi.h */
/* This is not a binary-compatible EFI_BOOT_SERVICES table */
typedef uintptr_t efi_status_t;

#define EFI_STATUS(n) (((uintptr_t)1 << (sizeof(uintptr_t) * CHAR_BIT - 1)) | (uintptr_t)(n))
#define EFI_SUCCESS 0
#define EFI_INVALID_PARAMETER EFI_STATUS(2)
#define EFI_BUFFER_TOO_SMALL EFI_STATUS(5)
#define EFI_DEVICE_ERROR EFI_STATUS(7)
#define EFI_OUT_OF_RESOURCES EFI_STATUS(9)
#define EFI_COMPROMISED_DATA EFI_STATUS(33)

struct efi_memory_descriptor {
    uint32_t Type;
    uint64_t PhysicalStart;
    uint64_t VirtualStart;
    uint64_t NumberOfPages;
    uint64_t Attribute;
};

enum efi_memory_type {
    EfiReservedMemoryType,
    EfiLoaderCode,
    EfiLoaderData,
    EfiBootServicesCode,
    EfiBootServicesData,
    EfiRuntimeServicesCode,
    EfiRuntimeServicesData,
    EfiConventionalMemory,
    EfiUnusableMemory,
    EfiACPIReclaimMemory,
    EfiACPIMemoryNVS,
    EfiMemoryMappedIO,
    EfiMemoryMappedIOPortSpace,
    EfiPalCode,
    EfiPersistentMemory,
    EfiMaxMemoryType
};

typedef efi_status_t (*efi_get_memory_map_t) (uintptr_t *MemoryMapSize, struct efi_memory_descriptor *MemoryMap,
		                              uintptr_t *MapKey, uintptr_t *DescriptorSize, uint32_t *DescriptorVersion);
typedef efi_status_t (*efi_allocate_pool_t) (enum efi_memory_type PoolType, uintptr_t Size, void **Buffer);

typedef efi_status_t (*efi_free_pool_t) (void *Buffer);

struct efi_boot_services {
    efi_get_memory_map_t GetMemoryMap;
    efi_allocate_pool_t AllocatePool;
    efi_free_pool_t FreePool;
};

#endif
