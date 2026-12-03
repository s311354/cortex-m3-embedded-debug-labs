#ifndef LAB27_MAC_FILTER_H
#define LAB27_MAC_FILTER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MAC_LEN 6U
#define MAX_FILTERS 8U
#define ETH_HEADER_LEN 14U

typedef struct {
	uint8_t mac[MAX_FILTERS][MAC_LEN];
	uint8_t count;
} FilterTable;

int add_filter(FilterTable *table, const uint8_t *Mac);

int remove_filter(FilterTable *table, const uint8_t *Mac);

bool accept_frame(const FilterTable *table, const uint8_t *frame, size_t len);

#endif
