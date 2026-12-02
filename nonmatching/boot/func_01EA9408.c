/* USA boot at 0x01EA9408. Isolated pinned/pinned link emitted 860 bytes for a 968-byte
 * retail body. 233 word positions differ, starting at +0x4.
 * Recover the retail join after signed first-value extraction and the running previous-
 * delta lifetime across the fill branch.
 */

/* Decode a sixteen-bit delta stream into its refill buffer. */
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
    short *cursor;
    short *end;
    Word value_width;
    Word signed_initial_value;
    unsigned char reserved[24];
    Word length_width;
    short *buffer;
} CoefficientStream16;

extern void radmemset16(void *buffer, unsigned int value, unsigned int bytes);

void func_01EA9408(CoefficientStream16 *stream, BitReader *input)
{
    Word bits, available;
    const Word *next;
    Word sign;
    unsigned int length;
    short *out;

    if (stream->cursor != stream->end)
        return;
    bits = input->bits;
    next = input->next;
    available = input->count;
    TAKE_BITS(length, stream->length_width);
    out = stream->buffer;

    if (length == 0) {
        stream->end = out;
        stream->cursor = out + 2;
    } else {
        unsigned short value;
        if (stream->signed_initial_value == 0) {
            TAKE_BITS(value, stream->value_width);
        } else {
            TAKE_BITS(value, stream->value_width - 1);
            if (value != 0) {
                TAKE_SIGN(sign);
                if (sign)
                    value = -value;
            }
        }

        *out++ = value;
        stream->end = stream->buffer + length;
        stream->cursor = stream->buffer;
        length--;
        while (length != 0) {
            unsigned int chunk = length <= 8 ? length : 8;
            Word width;
            TAKE_BITS(width, 4);
            length -= chunk;
            if (width == 0) {
                radmemset16(out, value, chunk * sizeof(*out));
                out += chunk;
            } else {
                do {
                    short delta;
                    TAKE_BITS(delta, width);
                    if (delta != 0) {
                        TAKE_SIGN(sign);
                        if (sign)
                            delta = -delta;
                    }
                    value += delta;
                    *out++ = value;
                } while (--chunk != 0);
            }
        }
    }
    input->count = available;
    input->next = next;
    input->bits = bits;
}
