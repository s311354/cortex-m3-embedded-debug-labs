#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include "memory_map.h"

EFI_STATUS EFIAPI
UefiMain (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
    LAB_MEMORY_MAP Map = { 0 };
    EFI_STATUS Status;
    UINTN Offset;
    EFI_MEMORY_DESCRIPTOR *Desc;

    (VOID) ImageHandle;
    (VOID) SystemTable;

    Print(L"Lab00: UEFI memory map\r\n");

    Status = ReadMemoryMap (gBS, &Map);

    if (EFI_ERROR (Status)) {
        Print (L"GetMemoryMap failed: %r\r\n", Status);
	return Status;
    }

    Print (L"Descriptors=%u Stride=%u Version=%u\r\n", Map.Size / Map.Stride, Map.Stride, (UINTN)Map.Version);

    for (Offset = 0; Offset < Map.Size; Offset += Map.Stride) {
        Desc = (EFI_MEMORY_DESCRIPTOR *) ((UINT8 *) Map.Buffer + Offset);
	Print (L"Type=%u Start=0x%Lx Pages=%Lu\r\n", (UINTN)Desc->Type, Desc->PhysicalStart, Desc->NumberOfPages);
    }

    Status = gBS->FreePool (Map.Buffer);

    Print (L"Lab00: %s\r\n", EFI_ERROR (Status) ? L"FAIL" : L"PASS");

    // Reture to firmware
    return Status;
}
