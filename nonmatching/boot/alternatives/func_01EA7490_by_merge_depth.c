/*
 * USA boot 0x01EA7490. Select a Huffman lookup table and derive the
 * symbol permutation encoded in the same bit stream.
 *
 * Separate merge paths by depth. The pinned USA boot link emits 4492 of
 * 4024 bytes and first differs at +0x0. Compare the depth-specific merge
 * expansion and local buffers against the common-path implementation.
 */
typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int remaining;
} HuffmanBits;

extern const unsigned char *D_01EFAFE0[16];
extern const unsigned char D_01F21D98[16];

static __inline__ unsigned int peek_bits(HuffmanBits *reader, unsigned int width)
{
    unsigned int bits = reader->bits;

    if (reader->remaining < width)
        bits |= *reader->next << reader->remaining;
    return bits & ((1U << width) - 1);
}

static __inline__ void skip_bits(HuffmanBits *reader, unsigned int width)
{
    unsigned int remaining = reader->remaining;

    if (remaining < width) {
        reader->bits = *reader->next++ >> (width - remaining);
        reader->remaining = remaining + 32 - width;
    } else {
        reader->bits >>= width;
        reader->remaining = remaining - width;
    }
}

static __inline__ unsigned int take_bits(HuffmanBits *reader, unsigned int width)
{
    unsigned int value = peek_bits(reader, width);

    skip_bits(reader, width);
    return value;
}

static __inline__ void merge_symbols(HuffmanBits *reader, unsigned char *dest,
                                     const unsigned char *left,
                                     const unsigned char *right, unsigned int side)
{
    unsigned int left_count = side;
    unsigned int right_count = side;
    unsigned int choices = peek_bits(reader, 2 * side - 1);
    unsigned int consumed = 0;

    while (left_count && right_count) {
        if (choices & 1) {
            *dest++ = *right++;
            --right_count;
        } else {
            *dest++ = *left++;
            --left_count;
        }
        choices >>= 1;
        ++consumed;
    }

    while (left_count) {
        *dest++ = *left++;
        --left_count;
    }
    while (right_count) {
        *dest++ = *right++;
        --right_count;
    }
    skip_bits(reader, consumed);
}

void func_01EA7490(HuffmanBits *stream, const unsigned char **lookup,
                   unsigned int *lookup_bits, unsigned char *symbols)
{
    HuffmanBits reader = *stream;
    unsigned int selector = take_bits(&reader, 4);
    const unsigned char *table = D_01EFAFE0[selector];
    unsigned int i;

    *lookup_bits = D_01F21D98[selector];
    *lookup = table;
    if (selector == 0) {
        for (i = 0; i < 16; ++i)
            symbols[i] = i;
    } else if (take_bits(&reader, 1)) {
        unsigned int explicit_count = take_bits(&reader, 3) + 1;
        unsigned int available = 0xffff;
        unsigned char *dest = symbols;

        for (i = 0; i < explicit_count; ++i) {
            unsigned int symbol = take_bits(&reader, 4);
            *dest++ = symbol;
            available &= ~(1U << symbol);
        }
        for (i = 0; available; ++i, available >>= 1) {
            if (available & 1)
                *dest++ = i;
        }
    } else {
        unsigned int depth = take_bits(&reader, 2);
        unsigned char pairs[16], groups[16], halves[16];
        unsigned char *pair_out = depth == 0 ? symbols : pairs;

        for (i = 0; i < 16; i += 2) {
            unsigned int swap = take_bits(&reader, 1);
            pair_out[i] = i + swap;
            pair_out[i + 1] = i + 1 - swap;
        }

        if (depth == 1) {
            merge_symbols(&reader, symbols, pairs, pairs + 2, 2);
            merge_symbols(&reader, symbols + 4, pairs + 4, pairs + 6, 2);
            merge_symbols(&reader, symbols + 8, pairs + 8, pairs + 10, 2);
            merge_symbols(&reader, symbols + 12, pairs + 12, pairs + 14, 2);
        } else if (depth > 1) {
            merge_symbols(&reader, groups, pairs, pairs + 2, 2);
            merge_symbols(&reader, groups + 4, pairs + 4, pairs + 6, 2);
            merge_symbols(&reader, groups + 8, pairs + 8, pairs + 10, 2);
            merge_symbols(&reader, groups + 12, pairs + 12, pairs + 14, 2);
            if (depth == 2) {
                merge_symbols(&reader, symbols, groups, groups + 4, 4);
                merge_symbols(&reader, symbols + 8, groups + 8, groups + 12, 4);
            } else {
                merge_symbols(&reader, halves, groups, groups + 4, 4);
                merge_symbols(&reader, halves + 8, groups + 8, groups + 12, 4);
                merge_symbols(&reader, symbols, halves, halves + 8, 8);
            }
        }
    }

    stream->remaining = reader.remaining;
    stream->next = reader.next;
    stream->bits = reader.bits;
}
