#include <zephyr/kernel.h>
#include <zephyr/net/ethernet.h>
#include <zephyr/sys/printk.h>

#include <string.h>

#include "mac_filter.h"

_Static_assert(MAC_LEN == NET_ETH_ADDR_LEN, "MAC size mismatch");

volatile unsigned int g_lab27_passed;
volatile unsigned int g_lab27_failed;
volatile bool g_lab27_finished;

static void check(bool passed, const char *label) {
	if (passed) {
		++g_lab27_passed;
	} else {
		++g_lab27_failed;
	}

	printk("%s: %s\n", label, passed ? "PASS" : "FAIL");
}

int main(void) {
	FilterTable table = {0};
	const uint8_t mac[MAC_LEN] = {0x02, 0, 0, 0, 0, 1};
	uint8_t frame[60] = {0};

	memcpy(frame, mac, MAC_LEN);
	frame[12] = 0x08;

	check(!accept_frame(&table, frame, sizeof(frame)), "empty table");
	check(add_filter(&table, mac) == 0, "add filter");
	check(accept_frame(&table, frame, sizeof(frame)), "destination match");
	check(!accept_frame(&table, frame, ETH_HEADER_LEN - 1U), "short header");
	check(remove_filter(&table, mac) == 0, "remove filter");
	check(!accept_frame(&table, frame, sizeof(frame)), "removed address");
	
	printk("Lab27: %u passed, %u failed\n", g_lab27_passed, g_lab27_failed);

	g_lab27_finished = true;
	return g_lab27_failed ? 1:0;
}
