/*
 * Isolated SN link, pinned (-O2 -G0). 724 bytes for a 568-byte body.
 * 181 differing words, first at +0x0.
 * Confirm the repeat-table field widths and combine the bounded
 * lookahead and consumption paths.
 */
/* USA boot: refill an eight-bit symbol run from a low-bit-first stream. */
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

extern void *radmemset(void *, int, unsigned int);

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

void func_01EA8D20(SymbolRun *run, BitStream *input)
{
    BitStream stream;
    unsigned int count, repeated, index, entry;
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
        repeated = peek_bits(&stream, 1);
        discard_bits(&stream, 1);
        if (repeated) {
            unsigned int symbol = peek_bits(&stream, 4);
            discard_bits(&stream, 4);
            radmemset(output, symbol, count);
        } else {
            for (index = 0; index < count; ++index) {
                entry = run->lookup[peek_bits(&stream, run->lookup_bits)];
                output[index] = run->symbols[entry & 15];
                discard_bits(&stream, entry >> 4);
            }
        }
    }
    *input = stream;
}
