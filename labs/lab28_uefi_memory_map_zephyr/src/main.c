#include "memory_map.h"
#include "efi_sim.h"

#include <zephyr/sys/printk.h>
#include <inttypes.h>

static struct memory_map map;
static uint64_t available;

volatile unsigned int lab28_stage;
volatile unsigned int last_stage;
volatile efi_status_t lab28_last_rc;

__attribute__((noinline)) void lab28_checkpoint(void) {
	__asm__ volatile ("nop");
}

int main(void) {
	struct efi_boot_services *bs = efi_sim_reset();
	efi_sim.grow = true;

	lab28_stage = 1U;
	lab28_checkpoint();

	lab28_last_rc = get_memory_map(bs, &map);

	if (lab28_last_rc != EFI_SUCCESS) {
		printk("LAB28 FAIL get_map\n");

		if (map.buffer) {
			bs->FreePool(map.buffer);
		}

		return 1;
	}

	lab28_stage = 2U;
	printk("LAB28 MAP descriptors=%u stride=%u retries=%u\n", (unsigned int)(map.size / map.desc_size),
		(unsigned int)map.desc_size, efi_sim.reads - 1U);
	lab28_checkpoint();

	lab28_last_rc = get_available_memory(&map, &available);
	
	lab28_stage = 3U;
	lab28_checkpoint();

	efi_status_t cleanup = bs->FreePool(map.buffer);

	if (cleanup == EFI_SUCCESS) {
		map = (struct memory_map) {0};
	}

	if (lab28_last_rc != EFI_SUCCESS || cleanup != EFI_SUCCESS ||
	    available != UINT64_C(36864) || efi_sim.allocations != 2U || 
	    efi_sim.frees != 2U || efi_sim.live) {
		printk("LAB28 FAIL total/cleanup\n");
		return 1;
	}

	last_stage = 4U;
	printk("LAB28 PASS conventional_bytes=%u alloc=%u free=%u\n", (unsigned int)available, efi_sim.allocations, 
		efi_sim.frees);
	lab28_checkpoint();

	return 0;
}
