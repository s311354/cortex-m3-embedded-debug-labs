#include "mac_filter.h"
#include <string.h>
#include <errno.h>

int add_filter(FilterTable *table, const uint8_t *Mac) {
	if (!table || !Mac)
		return -EINVAL;

	/* Check for duplicate MAC addresses */
	for (size_t i = 0; i < table->count; ++i) {
		if (memcmp(table->mac[i], Mac, MAC_LEN) == 0)
			return 0;
	}

	/* Check capacity */
	if (table->count >= MAX_FILTERS) {
		return -ENOSPC;
	}

	/* Insert a new MAC address */
	memcpy(table->mac[table->count], Mac, MAC_LEN);
	table->count++;

	return 0;
}

int remove_filter(FilterTable *table, const uint8_t *Mac) {
	if (!table || !Mac)
		return -EINVAL;

	for (size_t i = 0; i < table->count; ++i) {
		if (memcmp(table->mac[i], Mac, MAC_LEN) == 0) {
			/* Replace the removed entry with the last entry */
			if (i != table->count - 1U) {
				memcpy(table->mac[i], table->mac[table->count - 1U], MAC_LEN);
			}

			--table->count;

			return 0;
		}
	}

	return -ENOENT;
}

bool accept_frame(const FilterTable *table, const uint8_t *frame, size_t len) {
	if (!table || !frame || len < ETH_HEADER_LEN)
		return false;

	/* Destination MAC occupies the first six bytes */
	for (size_t i = 0; i < table->count; ++i) {
		if (memcmp(table->mac[i], frame, MAC_LEN) == 0)
			return true;
	}

	return false;
}
