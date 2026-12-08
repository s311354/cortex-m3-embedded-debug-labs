#ifndef LAB_MEMORY_MAP_H
#define LAB_MEMORY_MAP_H

#include <Uefi.h>

typedef struct {
    EFI_MEMORY_DESCRIPTOR *Buffer;
    UINTN Size;
    UINTN Key;
    UINTN Stride;
    UINT32 Version;
} LAB_MEMORY_MAP;

/* On success caller owns Buffer */
EFI_STATUS ReadMemoryMap (IN EFI_BOOT_SERVICES *Bs, OUT LAB_MEMORY_MAP *Map);

#endif
