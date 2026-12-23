/* RAC5 role
 * Symbol: func_01EA7490
 * Name: ReadCodeTable
 * Kind: descriptive
 * Subsystem: Bink / Video decoding
 * Confidence: high
 * Behavior: Reads which of sixteen code tables a stream of symbols uses, and
 *   the order of its sixteen symbols. Table 0 keeps the natural order.
 *   Otherwise the order is either a short list of symbols followed by the
 *   unused ones, or the result of a merge sort: single bits order the pairs,
 *   and one to three rounds merge the sorted lists with one choice bit per
 *   symbol. It stores the table, its longest code length, the symbols and the
 *   new state of the bit reader.
 * Evidence: ExpandBink calls it eight times before it decodes a frame.
 *   func_01EA8448 and func_01EA8728 read codes with the stored table, length
 *   and symbols. D_01EFAFE0 has sixteen pointers to code tables and D_01F21D98
 *   sixteen code lengths.
 * Scope: SCUS_976.15, BOOT 0x01EA7490, one placement
 */

/* USA boot 0x01EA7490, 4024 bytes. */
typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int left;
} BitReader;

extern const unsigned char *D_01EFAFE0[16];     /* code tables */
extern const unsigned char D_01F21D98[16];      /* longest code of each table */

#define GET_BITS(value, count)                                              \
{ \
    if (left >= (count)) {                                                  \
        value = bits & (0xFFFFFFFF >> (32 - (count)));                      \
        bits >>= (count);                                                   \
        left -= (count);                                                    \
    } else {                                                                \
        unsigned int word = *next;                                          \
        value = (bits | word << left) & (0xFFFFFFFF >> (32 - (count)));     \
        bits = word >> ((count) - left);                                    \
        left = left + 32 - (count);                                         \
        next++;                                                             \
    } \
}

#define GET_BIT(word)                                                       \
    (left ? (word = bits & 1, left--, bits >>= 1, word)                     \
          : (word = *next++, bits = word >> 1, left = 31, word & 1))

#define PEEK_BITS(value, count)                                             \
{ \
    if (left >= (count))                                                    \
        value = bits & (0xFFFFFFFF >> (32 - (count)));                      \
    else                                                                    \
        value = (bits | *next << left) & (0xFFFFFFFF >> (32 - (count))); \
}

#define SKIP_BITS(count)                                                    \
    {                                                                       \
        length = (count);                                                   \
        if (left >= length) {                                               \
            bits >>= length;                                                \
            left -= length;                                                 \
        } else {                                                            \
            bits = *next >> (length - left);                                \
            left = left + 32 - length;                                      \
            next++;                                                         \
        }                                                                   \
    }

/* Merge two sorted lists of COUNT symbols; one bit per symbol names the list.
   The three list positions are computed once, before the walk. */
#define MERGE(output, first, second, count)                                 \
    {                                                                       \
        unsigned int choice;                                                \
        unsigned char *out_start;                                           \
        const unsigned char *a_start;                                       \
        const unsigned char *b_start;                                       \
        unsigned char *out;                                                 \
        const unsigned char *a;                                             \
        const unsigned char *b;                                             \
        unsigned int a_left;                                                \
        unsigned int b_left;                                                \
        unsigned int used;                                                  \
                                                                            \
        PEEK_BITS(field, (count) * 2 - 1)                                   \
        choice = field;                                                     \
        out_start = (output);                                               \
        a_start = (first);                                                  \
        b_start = (second);                                                 \
        out = out_start;                                                    \
        a = a_start;                                                        \
        b = b_start;                                                        \
        a_left = (count);                                                   \
        b_left = (count);                                                   \
        used = 0;                                                           \
        do {                                                                \
            used++;                                                         \
            if (choice & 1) {                                               \
                *out++ = *b++;                                              \
                b_left--;                                                   \
            } else {                                                        \
                *out++ = *a++;                                              \
                a_left--;                                                   \
            }                                                               \
            choice >>= 1;                                                   \
        } while (a_left && b_left);                                         \
        if (a_left) {                                                       \
            do {                                                            \
                *out++ = *a++;                                              \
                a_left--;                                                   \
            } while (a_left);                                               \
        } else {                                                            \
            while (b_left) {                                                \
                *out++ = *b++;                                              \
                b_left--;                                                   \
            }                                                               \
        }                                                                   \
        SKIP_BITS(used)                                                     \
    }

void func_01EA7490(BitReader *reader, const unsigned char **codes, unsigned int *code_bits, unsigned char *symbols)
{
    unsigned char lists[16];
    unsigned char pairs[16];
    unsigned int left = reader->left;
    const unsigned int *next = reader->next;
    unsigned int bits = reader->bits;
    unsigned int table;
    unsigned int length;
    unsigned int field;
    unsigned int i;

    GET_BITS(table, 4)
    *codes = D_01EFAFE0[table];
    *code_bits = D_01F21D98[table];
    if (table == 0) {
        for (i = 0; i < 16; i++)
            symbols[i] = i;
    } else if (!GET_BIT(field)) {
        unsigned int depth;

        GET_BITS(depth, 2)
        if (depth == 0) {
            for (i = 0; i < 16; i += 2) {
                if (GET_BIT(field)) {
                    symbols[0] = i + 1;
                    symbols[1] = i;
                } else {
                    symbols[0] = i;
                    symbols[1] = i + 1;
                }
                symbols += 2;
            }
        } else {
            for (i = 0; i < 16; i += 2) {
                if (GET_BIT(field)) {
                    pairs[i] = i + 1;
                    pairs[i + 1] = i;
                } else {
                    pairs[i] = i;
                    pairs[i + 1] = i + 1;
                }
            }
            if (depth == 1) {
                MERGE(symbols, pairs, pairs + 2, 2)
                MERGE(symbols + 4, pairs + 4, pairs + 6, 2)
                MERGE(symbols + 8, pairs + 8, pairs + 10, 2)
                MERGE(symbols + 12, pairs + 12, pairs + 14, 2)
            } else {
                MERGE(lists, pairs, pairs + 2, 2)
                MERGE(lists + 4, pairs + 4, pairs + 6, 2)
                MERGE(lists + 8, pairs + 8, pairs + 10, 2)
                MERGE(lists + 12, pairs + 12, pairs + 14, 2)
                if (depth == 2) {
                    MERGE(symbols, lists, lists + 4, 4)
                    MERGE(symbols + 8, lists + 8, lists + 12, 4)
                } else {
                    MERGE(pairs, lists, lists + 4, 4)
                    MERGE(pairs + 8, lists + 8, lists + 12, 4)
                    MERGE(symbols, pairs, pairs + 8, 8)
                }
            }
        }
    } else {
        unsigned int last;
        unsigned int symbol;
        unsigned int unused;

        GET_BITS(last, 3)
        unused = 0xFFFF;
        i = 0;
        do {
            GET_BITS(symbol, 4)
            unused &= ~(1 << symbol);
            symbols[i] = symbol;
            i++;
        } while (i <= last);
        i = 0;
        do {
            if (unused & 1) {
                last++;
                symbols[last] = i;
            }
            unused >>= 1;
            i++;
        } while (unused);
    }
    reader->next = next;
    reader->bits = bits;
    reader->left = left;
}
