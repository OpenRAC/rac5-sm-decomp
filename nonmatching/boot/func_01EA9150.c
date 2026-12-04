/* USA boot at 0x01EA9150. Isolated pinned/pinned link emitted 592 bytes for a 696-byte
 * retail body. 162 word positions differ, starting at +0x24.
 * Recover the retail refill and lookup block placement while keeping the bit-reader state
 * scalar across radmemset. Resolve the aligned data reference before integration.
 */

/* Decode an eight-bit coefficient stream into its refill buffer. */
typedef unsigned int Word;

typedef struct {
    Word bits;
    const Word *next;
    Word count;
} BitReader;

static __inline__ Word mask_for(Word width)
{
    return ~0U >> ((32 - width) & 31);
}

#define TAKE_BITS(out, requested) do {                            \
    Word width_used = (requested);                                 \
    Word local_bits = bits;                                        \
    if (available < width_used) {                                  \
        Word next_word = *next++;                                  \
        local_bits |= next_word << (available & 31);                \
        bits = next_word >> ((width_used - available) & 31);        \
        available += 32;                                           \
    } else {                                                       \
        bits >>= width_used & 31;                                  \
    }                                                              \
    available -= width_used;                                       \
    (out) = local_bits & mask_for(width_used);                      \
} while (0)

#define TAKE_SIGN(out) do {                                       \
    if (available == 0) {                                          \
        available = 32;                                            \
        bits = *next++;                                            \
    }                                                              \
    available--;                                                   \
    (out) = bits & 1;                                              \
    bits >>= 1;                                                    \
} while (0)

typedef struct {
    signed char *cursor;
    signed char *end;
    Word value_width;
    Word signed_initial_value;
    signed char values[16];
    Word lookup_width;
    const unsigned char *lookup;
    Word length_width;
    signed char *buffer;
} CoefficientStream8;

extern void radmemset(void *buffer, int value, unsigned int bytes);

void func_01EA9150(CoefficientStream8 *stream, BitReader *input)
{
    Word bits, available;
    const Word *next;
    Word sign;
    unsigned int length;
    signed char *out;

    if (stream->cursor != stream->end)
        return;
    bits = input->bits;
    next = input->next;
    available = input->count;
    TAKE_BITS(length, stream->length_width);
    out = stream->buffer;

    if (length == 0) {
        stream->end = out;
        stream->cursor = out + 4;
    } else {
        stream->cursor = out;
        stream->end = out + length;
        TAKE_SIGN(sign);
        if (sign) {
            int value;
            TAKE_BITS(value, 4);
            if (value != 0) {
                TAKE_SIGN(sign);
                if (sign)
                    value = -value;
            }
            radmemset(out, (unsigned char)value, length);
        } else {
            unsigned int width = stream->lookup_width;
            unsigned int mask = mask_for(width);
            const unsigned char *lookup = stream->lookup;
            do {
                unsigned int key = bits;
                unsigned char code;
                int value;
                if (available < width)
                    key |= *next << (available & 31);
                code = lookup[key & mask];
                {
                    Word width_used = code >> 4;
                    if (available < width_used) {
                        bits = *next++ >> ((width_used - available) & 31);
                        available += 32;
                    } else {
                        bits >>= width_used;
                    }
                    available -= width_used;
                }
                value = stream->values[code & 15];
                if (value != 0) {
                    TAKE_SIGN(sign);
                    if (sign)
                        value = (signed char)-value;
                }
                *out++ = value;
            } while (--length != 0);
        }
    }
    input->count = available;
    input->next = next;
    input->bits = bits;
}
