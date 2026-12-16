#include "move_bytes.h"

bool range_valid(size_t capacity, size_t offset, size_t len) {
    /* check offset first to avoid underflow */
    return offset <= capacity && len <= capacity - offset;
}

bool move_bytes(uint8_t *buf, size_t capacity, size_t dst, size_t src, size_t len) {
    /* Validate all arguments before modifying the buffer */
    if (!range_valid(capacity, dst, len) || !range_valid(capacity, src, len))
	return false;

    /* No memory access is required for a zero-length copy */
    if (len == 0)
	return true;

    if (buf == NULL)
	return false;

    /* Copying a range onto itself requires no operation */
    if (dst == src)
	return true;

    if (dst < src) {
        /* Copy forward when destination starts before source */
	for (size_t i = 0; i < len; ++i) {
	    buf[dst + i] = buf[src + i];
	}
    } else {
        /* Copy backward when destination starts after source */
	for (size_t i = len ; i > 0; --i) {
	    buf[dst + i - 1] = buf[src + i - 1];
	}
    }

    return true;
}
