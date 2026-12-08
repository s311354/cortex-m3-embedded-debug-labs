#include "memory_map.h"

EFI_STATUS
ReadMemoryMap (IN EFI_BOOT_SERVICES *Bs, OUT LAB_MEMORY_MAP *Map)
{
    EFI_STATUS Status;
    UINTN Required = 0;
    UINTN Attempt;
    VOID *Buffer;
    UINTN Capacity;

    if (Map == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Map->Buffer = NULL;
    Map->Size = Map->Key = Map->Stride = 0;
    Map->Version = 0;

    if (Bs == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    Status = Bs->GetMemoryMap (&Required, NULL, &Map->Key, &Map->Stride, &Map->Version);

    if (Status != EFI_BUFFER_TOO_SMALL) {
        return EFI_ERROR (Status) ? Status : EFI_DEVIDE_ERROR;
    }

    for (Attempt = 0; Attempt < 4; ++Attempt) {
        if (Map->Stride < sizeof(EFI_MEMORY_DESCRIPTOR) ||
	    Map->Stride > MAX_UINTN / 2 ||
	    Required > MAX_UINTN - 2 * Map->Stride) {
	    return EFI_DEVIDE_ERROR;
	}

	Capacity = Required + 2 * Map->Stride;
	Buffer = NULL;
	Status = Bs->AllocatePool (EfiLoaderData, Capacity, &Buffer);

	if (EFI_ERROR (Status)) {
	    return Status;
	}

	Required = Capacity;
	Status = Bs->GetMemoryMap (&Required, Buffer, &Map->Key,
			           &Map->Stride, &Map->Version);

	if (Status == EFI_SUCCESS && Map->Stride >= sizeof(EFI_MEMORY_DESCRIPTOR) &&
	    Required != 0 && Required <= Capacity &&
	    Required % Map->Stride == 0) {
	    Map->Buffer = Buffer;
	    Map->Size = Required;
	    return EFI_SUCCESS;
	}

	Bs->FreePool (Buffer);

	if (Status != EFI_BUFFER_TOO_SMALL) {
	    return EFI_ERROR (Status) ? Status : EFI_DEVIDE_ERROR;
	}
    }

    return Status;
}
