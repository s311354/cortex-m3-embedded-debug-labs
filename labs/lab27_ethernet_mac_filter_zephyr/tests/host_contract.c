#include "mac_filter.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

static unsigned passed, failed;

#define CHECK(expr) do { \
		if (expr) { ++passed; } \
		else { ++failed; printf("FAIL line %d: %s\n", __LINE__, #expr); } \
} while (0)


static int run_contract(void) {
	FilterTable table = {0};
	FilterTable other = {0};

	uint8_t mac[MAC_LEN] = {0x02, 0, 0, 0, 0, 1};
	const uint8_t broadcast[MAC_LEN] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
	const uint8_t multicast[MAC_LEN] = {0x01, 0, 0x5e, 0, 0, 1};
	const uint8_t zero[MAC_LEN] = {0};
	uint8_t frame[60] = {0};
	uint8_t short_frame[13] = {0};
	passed = failed = 0;

	memcpy(frame, mac, MAC_LEN);
	frame[12] = 0x08;
	CHECK(!accept_frame(&table, frame, sizeof(frame)));
	CHECK(add_filter(NULL, mac) == -EINVAL);
	CHECK(add_filter(NULL, mac) == -EINVAL);
	CHECK(remove_filter(NULL, mac) == -EINVAL);
	CHECK(remove_filter(&table, NULL) == -EINVAL);
	CHECK(!accept_frame(NULL, frame, sizeof(frame)));
	CHECK(!accept_frame(&table, NULL, sizeof(frame)));
	CHECK(remove_filter(&table, mac) == -ENOENT);
	CHECK(add_filter(&table, mac) == 0);
	CHECK(accept_frame(&table, frame, sizeof(frame)));
	CHECK(accept_frame(&table, frame, ETH_HEADER_LEN));
	CHECK(!accept_frame(&table, short_frame, sizeof(short_frame)));
	CHECK(!accept_frame(&table, frame, 0));
	CHECK(!accept_frame(&other, frame, sizeof(frame)));
	CHECK(add_filter(&table, mac) == 0);

	mac[5] = 2;
	CHECK(accept_frame(&table, frame, sizeof(frame)));
	memcpy(frame + MAC_LEN, frame, MAC_LEN);
	memcpy(frame, mac, MAC_LEN);
	CHECK(!accept_frame(&table, frame, sizeof(frame)));

	for (uint8_t i = 2; i <= MAX_FILTERS; ++i) {
		mac[5] = i;
		CHECK(add_filter(&table, mac) == 0);
	}

	mac[5] = 9;
	CHECK(add_filter(&table, mac) == -ENOSPC);
	memcpy(frame, mac, MAC_LEN);
	CHECK(!accept_frame(&table, frame, sizeof(frame)));

	mac[5] = 8;
	CHECK(add_filter(&table, mac) == 0);

	for (uint8_t i = 1; i <= MAX_FILTERS; ++i) {
		mac[5] = i;
		memcpy(frame, mac, MAC_LEN);
		CHECK(accept_frame(&table, frame, sizeof(frame)));
	}

	mac[5] = 4;
	CHECK(remove_filter(&table, mac) == 0);
	CHECK(remove_filter(&table, mac) == -ENOENT);
	memcpy(frame, mac, MAC_LEN);
	CHECK(!accept_frame(&table, frame, sizeof(frame)));
	mac[5] = 9;
	CHECK(add_filter(&table, mac) == 0);
	memcpy(frame, mac, MAC_LEN);
	CHECK(accept_frame(&table, frame, sizeof(frame)));
	for (uint8_t i = 1; i <= 9; ++i) {
		if (i == 4)
			continue;

		mac[5] = i;
		CHECK(remove_filter(&table, mac) == 0);
	}

	CHECK(!accept_frame(&table, frame, sizeof(frame)));
	memcpy(frame, broadcast, MAC_LEN);
	CHECK(!accept_frame(&table, frame, sizeof(frame)));
	CHECK(add_filter(&table, broadcast) == 0);
	CHECK(accept_frame(&table, frame, sizeof(frame)));
	memcpy(frame, multicast, MAC_LEN);
	CHECK(!accept_frame(&table, frame, sizeof(frame)));
	CHECK(add_filter(&table, multicast) == 0);
	CHECK(accept_frame(&table, frame, sizeof(frame)));
	memcpy(frame, zero, MAC_LEN);
	CHECK(!accept_frame(&table, frame, sizeof(frame)));
	CHECK(add_filter(&table, zero) == 0);
	CHECK(accept_frame(&table, frame, sizeof(frame)));

	printf("MAC filter contract: %u passed, %u failed\n", passed, failed);

	return failed ? 1: 0;
}

int main(void) {
    return run_contract();
}
