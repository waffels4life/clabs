#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define LAMP_COUNT 8

/*
    We know that each bit is either a zero or a one. Eight bits together
    make up one byte. Numbering starts from the right, beginning at zero.

    bit:     7    6    5    4    3    2    1    0
    value: 128   64   32   16    8    4    2    1

    [*] shift
    This means moving the number 1 five spaces to the left: 1 << 5
        1        ->  00000001   (1)
        1 << 1   ->  00000010   (2)
        1 << 5   ->  00100000   (32)

    [*] Turning on
    "OR" operator: If at least one of the two bits is 1, the result is 1.
        reg |= (1 << 5);     same as: reg = reg | (1 << 5);
        reg     00000101
        mask    00100000
        OR      --------
        result  00100101

    [*] Turning Off
    This involves two stages. First, the "NOT" operator inverts all the bits in the mask:
        mask    00100000
        ~mask   11011111

    Then, for the "AND" operator: the result is 1 only when both are 1.
        reg &= ~(1 << 5);
        reg     00100101
        ~mask   11011111
        AND     --------
        result  00000101

    [*] Inverting

    "Exclusive OR" operator: If two bits are different, the result is one.
        reg ^= (1 << 5);
        first time:   00000101 ^ 00100000 = 00100101
        second time:  00100101 ^ 00100000 = 00000101

    [*] Reading
        int on = (reg >> 5) & 1;
        reg           00100101
        reg >> 5      00000001
        & 1           00000001   ->  on = 1

    SHIFT:    1 << n              - Create a mask for bit n.
    TURN ON:  reg |= mask         - Set bit n to 1.
    TURN OFF: reg &= ~mask        - Set bit n to 0.
    TOGGLE:   reg ^= mask         - Invert bit n.
    READ:     (reg >> n) & 1      - Read the state of bit n.
*/

void bit_flag() {
    uint8_t reg = 0b00001010;

    // << 0 does nothing.
    // reg     00001010
    // mask    00000001
    // OR      --------
    // result  00001011 -> 11
    reg |= 1 << 0;
    // x << 0   ->  x     shifting by zero: no change
    // x | 0    ->  x     OR with zero: no change
    // x | 1    ->  sets bit 0
    // reg |= (1 << 0);   bit 0
    // reg |= (1 << 3);   bit 3


    // bit:    76543210
    // reg     00001011
    // ~mask   11110111
    // AND     --------
    // result  00000011
    reg &= ~(1 << 3);


    // bit:    76543210
    // reg     00000011
    // mask    10000000
    // XOR     --------
    // result  10000011
    reg ^=  (1 << 7);
}

void lamp_ex(void) {
    uint8_t leds = 0b11110000;
    leds |= (1 << 1);
    leds &= ~(1 << 6);

    const int zero_state = leds & (1 << 0);
    if (zero_state == 1) printf("ON");
    else printf("OFF");
}

bool is_lamp_on(const uint8_t leds, const uint8_t n) {
    return (leds >> n) & 1;
}

void print_lamp(const uint8_t leds, const uint8_t n) {
    if (n > 7) {
        printf("Invalid index: %u\n", (unsigned) n);
        return;
    }
    printf("%d\n", is_lamp_on(leds, n));
}

uint8_t count_lamps_on(const uint8_t leds) {
    uint8_t count = 0;
    for (uint8_t n = 0; n < LAMP_COUNT; n++) {
        if (is_lamp_on(leds, n)) {
            count++;
        }
    }
    return count;
}

void print_bin(uint8_t n);

void light_dance(void) {

    uint8_t leds = 0b00000000;

    for (uint8_t n = 0; n < LAMP_COUNT; n++) {
        leds |= (1 << n);
        print_bin(leds);

        leds &= ~(1 << n);
    }
}

void print_bin(const uint8_t n) {
    printf("0b");
    for (int8_t i = LAMP_COUNT - 1; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
    }
    printf("\n");
}