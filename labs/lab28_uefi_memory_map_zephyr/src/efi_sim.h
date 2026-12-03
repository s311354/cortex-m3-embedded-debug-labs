#ifndef LAB28_EFI_SIM_H
#define LAB28_EFI_SIM_H

#include "efi.h"
#include <stdbool.h>

struct efi_sim_state {
    unsigned int queries;
    unsigned int allocations;
    unsigned int frees;
    unsigned int reads;
    bool live;
    bool grow;
    bool always_too_small;
    bool fail_probe;
    bool fail_alloc;
    bool fail_read;
    bool fail_free;
    bool malformed;
};

struct efi_boot_services *efi_sim_reset(void);

extern struct efi_sim_state efi_sim;

#endif
