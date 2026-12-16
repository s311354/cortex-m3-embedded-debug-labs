#include "memory_map.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static unsigned live, allocations, calls, mode;

static EFI_STATUS getmap(UINTN *size, EFI_MEMORY_DESCRIPTOR *buf, UINTN *key, UINTN *stride, UINT32 *version) {
    (void)key;
    ++calls;
    *stride = sizeof(*buf) + 8;
    *version = 1;

    if (!buf) {
        *size = *stride;
	return EFI_BUFFER_TOO_SMALL;
    }

    if (mode == 2)
        return EFI_DEVIDE_ERROR;

    if (mode == 3 || (mode == 1 && calls == 2)) {
        *size += *stride;
	return EFI_BUFFER_TOO_SMALL;
    }

    if (mode == 4) {
        *stride = 0;
	return EFI_SUCCESS;
    }

    assert(*size >= 2 * (*stride));

    *size = 2 * *stride;

    memset(buf, 0, *size);
    return EFI_SUCCESS;
}

static EFI_STATUS allocate(EFI_MEMORY_TYPE type, UINTN size, VOID **buf) {
    assert(type == EfiLoaderData);

    if (mode == 5)
	return EFI_OUT_OF_RESOURCES;

    *buf = malloc(size);

    if (!*buf)
	return EFI_OUT_OF_RESOURCES;

    ++live;
    ++allocations;
    return EFI_SUCCESS;
}

static EFI_STATUS release(VOID *buf) {
    assert(live == 1 && buf);
    --live;

    free(buf);
    return EFI_SUCCESS;
}

int main(void) {
    EFI_BOOT_SERVICES bs = {getmap, allocate, release};
    LAB_MEMORY_MAP map = { 0 };

    const EFI_STATUS expected[] = { EFI_SUCCESS, EFI_SUCCESS, EFI_DEVIDE_ERROR,
	                            EFI_BUFFER_TOO_SMALL, EFI_DEVIDE_ERROR, EFI_OUT_OF_RESOURCES };

    assert(ReadMemoryMap(NULL, &map) == EFI_INVALID_PARAMETER && !map.Buffer);
    assert(ReadMemoryMap(&bs, NULL) == EFI_INVALID_PARAMETER);

    for (mode = 0; mode < sizeof(expected)/sizeof(expected[0]); ++mode) {
	live = allocations = calls = 0;

	assert(ReadMemoryMap(&bs, &map) == expected[mode]);

	if (mode < 2) {
	    assert(live == 1 && map.Size / map.Stride == 2);
	    assert(map.Stride > sizeof(EFI_MEMORY_DESCRIPTOR));
	    assert(release(map.Buffer) == EFI_SUCCESS);
	} else {
	    assert(live == 0 && map.Buffer == NULL);
	}

	if (mode == 1)
	    assert(allocations == 2);

	if (mode == 3)
	    assert(allocations == 4);

	puts("PASS");
    }

    puts("Lab00 host contracts: 8 scenarios passed");

    return 0;
}



