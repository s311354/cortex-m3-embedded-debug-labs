#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include "move_bytes.h"

EFI_STATUS EFIAPI UefiMain(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable) {
    uint8_t buffer[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    bool ok;
    (void) ImageHandle;
    (void) SystemTable;

    ok = move_bytes(buffer, sizeof(buffer), 2, 0, 4);

    if (!ok || buffer[0] != 'A' || buffer[1] != 'B' ||
	buffer[2] != 'A' || buffer[3] != 'B' ||
	buffer[4] != 'C' || buffer[5] != 'D' ||
	buffer[6] != 'G' || buffer[7] != 'H') {
        Print(L"LAB01 FAIL: overlap-safe move\n");
	return EFI_ABORTED;
    }

    Print(L"LAB01 PASS: overlap-safe move\n");
    return EFI_SUCCESS;
}
