/* Minimal host test double  */
#ifndef SHIM_UEFI_H
#define SHIM_UEFI_H

#include <stddef.h>
#include <stdint.h>

#define IN
#define OUT
#define VOID void

#define MAX_UINTN SIZE_MAX

typedef size_t   UINTN;
typedef uint32_t UINT32;
typedef uint8_t  UINT8;
typedef uint64_t UINT64;
typedef UINTN    EFI_STATUS;

#define ERROR_BIT ((UINTN) 1 << (sizeof(UINTN)*8 - 1))

#define EFI_SUCCESS           ((EFI_STATUS)0)
#define EFI_INVALID_PARAMETER (ERROR_BIT|2u)
#define EFI_BUFFER_TOO_SMALL  (ERROR_BIT|5u)
#define EFI_DEVIDE_ERROR      (ERROR_BIT|7u)
#define EFI_OUT_OF_RESOURCES  (ERROR_BIT|9u)

#define EFI_ERROR(s)          (((s)&ERROR_BIT)!=0)

typedef enum { EfiLoaderData = 2 } EFI_MEMORY_TYPE;

typedef struct {
    UINT32 Type;
    UINT64 PhysicalStart, VirtualStart, NumberOfPages, Attribure;
} EFI_MEMORY_DESCRIPTOR;

typedef struct {
    EFI_STATUS (*GetMemoryMap) (UINTN *, EFI_MEMORY_DESCRIPTOR *, UINTN *, UINTN *, UINT32 *);
    EFI_STATUS (*AllocatePool)(EFI_MEMORY_TYPE, UINTN, VOID **);
    EFI_STATUS (*FreePool)(VOID *);
} EFI_BOOT_SERVICES;

#endif
