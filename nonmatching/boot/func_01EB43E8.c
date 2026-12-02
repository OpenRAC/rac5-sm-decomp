/* USA boot, measured December 2026 with pinned and pinned.
 * Linked text is 1388 of 1440 bytes. 358 words differ, first byte +0x0.
 * Retry with separate scalar bit-reader state and compare the load/refill
 * blocks before changing the pending queue again.
 */

typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int remaining;
} BitReader;

static __inline__ unsigned int read_bit(unsigned int *bits,
                                       const unsigned int **next,
                                       unsigned int *remaining)
{
    unsigned int value = *bits;

    if (*remaining == 0) {
        value = *(*next)++;
        *remaining = 31;
    } else {
        --*remaining;
    }
    *bits = value >> 1;
    return value & 1;
}

void func_01EB43E8(signed char *coefficients, BitReader *reader, int last_change)
{
    /* Up to 64 deferred coefficients and thirteen entries grown from roots. */
    unsigned char pending[64 + 13];
    unsigned char active[64];
    unsigned int bits = reader->bits;
    const unsigned int *next = reader->next;
    unsigned int remaining = reader->remaining;
    unsigned char passes;
    unsigned char *first = pending + 64;
    unsigned char *end = first + 4;
    int active_count = 0;
    int changes = 0;
    int delta;

    if (remaining < 3) {
        unsigned int refill = *next++;
        passes = (bits | (refill << remaining)) & 7;
        bits = refill >> (3 - remaining);
        remaining += 29;
    } else {
        passes = bits & 7;
        bits >>= 3;
        remaining -= 3;
    }
    ++passes;
    delta = (signed char)(1 << (passes - 1));
    first[0] = 16;
    first[1] = 96;
    first[2] = 176;
    first[3] = 2;

    for (; passes != 0; --passes, delta >>= 1) {
        unsigned char *entry;
        int i;

        for (i = 0; i < active_count; ++i) {
            if (read_bit(&bits, &next, &remaining)) {
                signed char *coefficient = coefficients + active[i];
                int value = *coefficient;

                *coefficient = value < 0 ? value - delta : value + delta;
                if (changes++ == last_change)
                    goto finish;
            }
        }

        entry = first;
        while (entry < end) {
            unsigned char token = *entry;
            unsigned char index = token >> 2;

            if (token == 0 || !read_bit(&bits, &next, &remaining)) {
                ++entry;
                continue;
            }
            switch (token & 3) {
            case 0:
                *entry = (index + 4) * 4 + 1;
                goto expand;
            case 1:
                *entry = index * 4 + 2;
                *end++ = (index + 4) * 4 + 2;
                *end++ = (index + 8) * 4 + 2;
                *end++ = (index + 12) * 4 + 2;
                break;
            case 2:
                *entry++ = 0;
expand:
#define EXPAND_COEFFICIENT()                                             \
                do {                                                     \
                    if (read_bit(&bits, &next, &remaining)) {              \
                        *--first = index * 4 + 3;                         \
                    } else {                                             \
                        active[active_count++] = index;                  \
                        coefficients[index] =                            \
                            read_bit(&bits, &next, &remaining)           \
                            ? -delta : delta;                            \
                        if (changes++ == last_change)                    \
                            goto finish;                                 \
                    }                                                    \
                } while (0)
                EXPAND_COEFFICIENT();
                ++index;
                EXPAND_COEFFICIENT();
                ++index;
                EXPAND_COEFFICIENT();
                ++index;
                EXPAND_COEFFICIENT();
#undef EXPAND_COEFFICIENT
                break;
            case 3:
                active[active_count++] = index;
                coefficients[index] = read_bit(&bits, &next, &remaining)
                    ? -delta : delta;
                if (changes++ == last_change)
                    goto finish;
                *entry++ = 0;
                break;
            }
        }
    }

finish:
    reader->remaining = remaining;
    reader->next = next;
    reader->bits = bits;
}
