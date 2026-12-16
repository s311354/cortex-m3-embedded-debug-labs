#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "move_bytes.h"

static void test_range(void) {
    assert(range_valid(8, 0, 8));
    assert(range_valid(8, 8, 0));
    assert(!range_valid(8, 9, 0));
    assert(!range_valid(8, 6, 3));
    assert(!range_valid(SIZE_MAX, SIZE_MAX - 1, 3));
}

static void check_move(size_t dst, size_t src, size_t len, const char *expected) {
    uint8_t b[] = "ABCDEFGH";
    assert(move_bytes(b, 8, dst, src, len));
    assert(memcmp(b, expected, sizeof(b)) == 0);
}

static void test_moves(void) {
    check_move(5, 0, 3, "ABCDEABC");
    check_move(2, 0, 4, "ABABCDGH");
    check_move(0, 2, 4, "CDEFEFGH");
    check_move(0, 0, 8, "ABCDEFGH");
    check_move(0, 8, 0, "ABCDEFGH");

    assert(move_bytes(NULL, 0, 0, 0, 0));
}

static void test_rejection_is_atomic(void) {
    uint8_t b[] = "ABCDEFGH";
    uint8_t original[sizeof(b)];
    
    memcpy(original, b, sizeof(b));
    assert(!move_bytes(b, 8, 0, 6, 4));
    assert(memcmp(b, original, sizeof(b)) == 0);
    assert(!move_bytes(b, 8, 7, 0, 2));
    assert(memcmp(b, original, sizeof(b)) == 0);
    assert(!move_bytes(NULL, 8, 0, 0, 1));
    assert(!move_bytes(b, SIZE_MAX, 0, SIZE_MAX - 1, 3));
}

int main(void) {
    test_range();
    test_moves();
    test_rejection_is_atomic();

    puts("LAB01 HOST TESTS PASS");
    return 0;
}
