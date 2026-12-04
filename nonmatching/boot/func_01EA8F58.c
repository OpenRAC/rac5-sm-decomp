/*
 * Isolated SN link, pinned (-O2 -G0). 612 bytes for a 500-byte body.
 * 151 differing words, first at +0x4.
 * Recover the bounded two-symbol lookahead and use the callers to
 * confirm the decoder fields.
 */
/* USA boot: refill byte pairs of table-decoded four-bit symbols. */
typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int remaining;
} BitStream;

typedef struct {
    unsigned char *cursor;
    unsigned char *end;
    unsigned int reserved[2];
    unsigned char symbols[16];
    unsigned int lookup_bits;
    const unsigned char *lookup;
    unsigned int count_bits;
    unsigned char *output;
} SymbolRun;

static __inline__ unsigned int peek_bits(const BitStream *stream, unsigned int count)
{
    unsigned int bits = stream->bits;
    if (stream->remaining < count)
        bits |= *stream->next << (stream->remaining & 31);
    return bits & (~0U >> ((32 - count) & 31));
}

static __inline__ void discard_bits(BitStream *stream, unsigned int count)
{
    if (stream->remaining >= count) {
        stream->bits >>= count & 31;
        stream->remaining -= count;
    } else {
        stream->bits = *stream->next++ >> ((count - stream->remaining) & 31);
        stream->remaining += 32 - count;
    }
}

static __inline__ unsigned int take_symbol(const SymbolRun *run, BitStream *stream)
{
    unsigned int entry = run->lookup[peek_bits(stream, run->lookup_bits)];
    unsigned int value = run->symbols[entry & 15];

    discard_bits(stream, entry >> 4);
    return value;
}

void func_01EA8F58(SymbolRun *run, BitStream *input)
{
    BitStream stream;
    unsigned int count, first, second;
    unsigned char *output;

    if (run->cursor != run->end)
        return;
    stream = *input;
    count = peek_bits(&stream, run->count_bits);
    discard_bits(&stream, run->count_bits);
    output = run->output;
    if (count == 0) {
        run->end = output;
        run->cursor = output + 4;
    } else {
        run->cursor = output;
        run->end = output + count;
        do {
            first = take_symbol(run, &stream);
            second = take_symbol(run, &stream);
            *output++ = first | (second << 4);
        } while (--count != 0);
    }
    *input = stream;
}
