/* RAC5 role
 * Symbol: func_01EA8F58
 * Name: ReadTwoColorMaskRow
 * Kind: descriptive
 * Subsystem: Bink / Video decoding
 * Confidence: high
 * Behavior: Unpacks the next row of pattern bytes of a movie frame when the
 *   last row is used up. It reads the number of bytes from the bit stream,
 *   then two code table symbols per byte, the low half first. A count of zero
 *   closes the row.
 * Evidence: func_01EA9860 calls it for the bundle whose bytes choose between
 *   two colors for each pixel of a block. The code table and the symbol order
 *   in the bundle come from func_01EA7490.
 * Scope: SCUS_976.15, BOOT 0x01EA8F58, one placement
 */

/* USA boot 0x01EA8F58, 500 bytes. */
typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int count;
} BitReader;

typedef struct {
    unsigned char *cursor;
    unsigned char *end;
    unsigned int reserved08[2];
    unsigned char symbols[16];
    unsigned int code_bits;
    const unsigned char *codes;
    unsigned int length_bits;
    unsigned char *start;
} Bundle;

#define LOW_BITS(n) (0xFFFFFFFF >> (32 - (n)))

/* Takes the next n bits of the stream; bits, next and count hold the reader. */
#define GET_BITS(value, n)                                      \
{ \
    if (count >= (n)) {                                         \
        value = bits & LOW_BITS(n);                             \
        bits >>= (n);                                           \
        count -= (n);                                           \
    } else {                                                    \
        unsigned int word = *next;                              \
        value = (bits | (word << count)) & LOW_BITS(n);         \
        bits = word >> ((n) - count);                           \
        count = count + 32 - (n);                               \
        next++;                                                 \
    } \
}

/* Decodes one symbol: an entry of codes is a symbol index and a code length. */
#define GET_SYMBOL(value, table, symbols, n)                    \
    {                                                           \
        unsigned int entry;                                     \
                                                                \
        if (count >= (n)) {                                     \
            entry = (table)[bits & LOW_BITS(n)];                \
            value = (symbols)[entry & 15];                      \
            entry >>= 4;                                        \
            bits >>= entry;                                     \
            count -= entry;                                     \
        } else {                                                \
            unsigned int word = *next;                          \
                                                                \
            entry = (table)[(bits | (word << count)) & LOW_BITS(n)];\
            value = (symbols)[entry & 15];                      \
            entry >>= 4;                                        \
            if (count >= entry) {                               \
                bits >>= entry;                                 \
                count -= entry;                                 \
            } else {                                            \
                bits = word >> (entry - count);                 \
                count = count + 32 - entry;                     \
                next++;                                         \
            }                                                   \
        }                                                       \
    }

void func_01EA8F58(Bundle *bundle, BitReader *reader)
{
    if (bundle->cursor == bundle->end) {
        unsigned int count = reader->count;
        const unsigned int *next = reader->next;
        unsigned int bits = reader->bits;
        unsigned int length;

        GET_BITS(length, bundle->length_bits)
        if (length) {
            const unsigned char *codes;
            unsigned int code_bits;
            unsigned char *out;

            bundle->cursor = bundle->start;
            bundle->end = bundle->start + length;
            out = bundle->cursor;
            codes = bundle->codes;
            code_bits = bundle->code_bits;
            do {
                unsigned int low, high;

                --length;
                GET_SYMBOL(low, codes, bundle->symbols, code_bits)
                GET_SYMBOL(high, codes, bundle->symbols, code_bits)
                *out++ = low | (high << 4);
            } while (length);
        } else {
            bundle->end = bundle->start;
            bundle->cursor = bundle->start + 4;
        }
        reader->next = next;
        reader->bits = bits;
        reader->count = count;
    }
}
