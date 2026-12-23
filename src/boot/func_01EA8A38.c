/* RAC5 role
 * Symbol: func_01EA8A38
 * Name: ReadColorByteRow
 * Kind: descriptive
 * Subsystem: Bink / Video decoding
 * Confidence: high
 * Behavior: Unpacks the next row of color bytes of a movie frame when the
 *   last row is used up. It reads the number of values from the bit stream,
 *   then two symbols per value: the high four bits use the code table chosen
 *   by the last high value, the low four bits one fixed table. A flag bit asks
 *   for one value that fills the whole row. The last high value is kept for
 *   the next row, and a count of zero closes the row.
 * Evidence: func_01EA9860 selects it when flag 0x8000 is not set and calls
 *   it through a pointer; func_01EA8728 is the function for the other case.
 *   The table set is filled by sixteen calls of func_01EA7490.
 * Scope: SCUS_976.15, BOOT 0x01EA8A38, one placement
 */

/* USA boot 0x01EA8A38, 744 bytes. */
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

/* Takes one bit of the stream; word is a scratch variable. */
#define GET_BIT(word)                                           \
    (count ? (word = bits & 1, --count, bits >>= 1, word)       \
           : (word = *next, count = 31, next++, bits = word >> 1, word & 1))

/* One symbol order and code table for each value of the preceding high half. */
typedef struct {
    unsigned char symbols[16][16];
    unsigned int code_bits[16];
    const unsigned char *codes[16];
    unsigned int previous;
} HighTables;

extern void radmemset(void *, int, unsigned int);

void func_01EA8A38(Bundle *bundle, BitReader *reader, HighTables *tables)
{
    if (bundle->cursor == bundle->end) {
        unsigned int count = reader->count;
        const unsigned int *next = reader->next;
        unsigned int bits = reader->bits;
        int length;

        GET_BITS(length, bundle->length_bits)
        if (length) {
            unsigned char *out;
            const unsigned char *symbols;
            unsigned int code_bits;
            unsigned int previous;
            unsigned int word;
            const unsigned char *codes;
            unsigned int high;

            bundle->cursor = bundle->start;
            bundle->end = bundle->start + length;
            out = bundle->start;
            code_bits = bundle->code_bits;
            symbols = bundle->symbols;
            codes = bundle->codes;
            previous = tables->previous;
            if (GET_BIT(word))
                length = -length - 20;
            do {
                unsigned int low;

                --length;
                GET_SYMBOL(high, tables->codes[previous], tables->symbols[previous],
                           tables->code_bits[previous])
                previous = high;
                GET_SYMBOL(low, codes, symbols, code_bits)
                *out++ = low | (high << 4);
            } while (length > 0);
            if (length < -22)
                radmemset(bundle->start, bundle->start[0], -(length + 21));
            tables->previous = high;
        } else {
            bundle->end = bundle->start;
            bundle->cursor = bundle->start + 4;
        }
        reader->next = next;
        reader->bits = bits;
        reader->count = count;
    }
}
