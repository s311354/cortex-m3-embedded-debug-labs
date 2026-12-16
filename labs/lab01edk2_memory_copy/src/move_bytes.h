#ifndef LAB01_MOVE_BYTES_H
#define LAB01_MOVE_BYTES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Return true iff [offset, offset + len] is within [0, capacity] */
bool range_valid(size_t capacity, size_t offset, size_t len);

/* In-place move */
bool move_bytes(uint8_t *buf, size_t capacity, size_t dst, size_t src, size_t len);

#endif
