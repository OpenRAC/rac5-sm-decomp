/* RAC5 role
 * Symbol: ReadBPLossless
 * Name: ReadBPLossless
 * Kind: recovered
 * Subsystem: Bink / Video decoding
 * Confidence: high
 * Behavior: Reads the coefficients of a lossless residual block from a bit
 *   stream, one bit plane after the other. A list of groups and single
 *   coefficients tells which positions still wait: a set bit splits a group,
 *   or reads the low bits and the sign of a coefficient that starts in this
 *   plane, and coefficients that start later are put in front of the list. The
 *   last plane adds values of 1 or -1. The stream position is stored back, and
 *   the 64 values are copied to the output in block order.
 * Evidence: The boot symbol table names this address. The body only touches
 *   its two arguments and local tables: a stream record with bits, pointer and
 *   bit count, and 64 signed 16-bit values. The first value of the block is
 *   not written here; who supplies it is not established.
 * Scope: SCUS_976.15, BOOT 0x01EB3870, one placement
 */

/* USA boot 0x01EB3870, 2936 bytes. */
typedef unsigned int Quad __attribute__((mode(TI)));

typedef struct {
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;
} VarBits;

/* Reads the next bit of the stream held in bits, cur and bitlen. */
#define GetBit(word) \
    ((bitlen != 0) ? (word = bits & 1, bitlen--, bits >>= 1, word) : (word = *cur++, bitlen = 31, bits = word >> 1, word & 1))

/* Reads len bits of the stream; mask has the low len bits set. */
#define GetBits(value, type, len, mask) \
{ \
    if (bitlen >= (len)) { \
        value = (type)(bits & (mask)); \
        bits >>= (len); \
        bitlen -= (len); \
    } else { \
        unsigned int next = *cur++; \
        value = (type)((bits | (next << bitlen)) & (mask)); \
        bits = next >> ((len) - bitlen); \
        bitlen = bitlen + 32 - (len); \
    } \
}

/* Keeps a coefficient for the next plane, or reads its low bits and its sign. */
#define ReadCoefficient() \
{ \
    if (GetBit(word)) { \
        *--first = (index << 2) + 3; \
    } else { \
        short value; \
        GetBits(value, short, width, 0xFFFFFFFF >> (32 - width)); \
        value |= msb; \
        ((unsigned short *)block)[index] = GetBit(word) ? -value : value; \
    } \
}

/* The same for the last plane, where every new coefficient is 1 or -1. */
#define ReadUnit() \
    if (GetBit(word)) \
        *--first = (index << 2) + 3; \
    else \
        ((unsigned short *)block)[index] = GetBit(word) ? -1 : 1;

void ReadBPLossless(unsigned int *out, VarBits *stream)
{
    unsigned char list[0x90];
    Quad block[8];
    unsigned char *first;
    unsigned char *last;
    unsigned char *entry;
    unsigned char planes;
    unsigned char width;
    short msb;
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;

    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    block[4] = 0;
    block[5] = 0;
    block[6] = 0;
    block[7] = 0;

    bitlen = stream->bitlen;
    cur = stream->cur;
    bits = stream->bits;

    GetBits(planes, unsigned char, 4, 15);

    first = list + 0x44;
    first[0] = 4 << 2;
    first[1] = 24 << 2;
    first[2] = 44 << 2;
    first[3] = (1 << 2) + 3;
    first[4] = (2 << 2) + 3;
    first[5] = (3 << 2) + 3;
    last = first + 6;
    msb = 1 << (planes - 1);

    for (width = planes; width > 1; msb >>= 1) {
        width--;
        entry = first;
        while (entry < last) {
            unsigned char index = *entry;
            unsigned int word;

            if (index && GetBit(word)) {
                switch (index & 3) {
                case 0:
                    index >>= 2;
                    *entry = ((index + 4) << 2) + 1;
                    goto four;
                case 1:
                    index >>= 2;
                    *entry = (index << 2) + 2;
                    *last++ = ((index + 4) << 2) + 2;
                    *last++ = ((index + 8) << 2) + 2;
                    *last++ = ((index + 12) << 2) + 2;
                    continue;
                case 2:
                    index >>= 2;
                    *entry++ = 0;
                four:
                    ReadCoefficient();
                    index++;
                    ReadCoefficient();
                    index++;
                    ReadCoefficient();
                    index++;
                    ReadCoefficient();
                    continue;
                case 3: {
                    short value;

                    index >>= 2;
                    GetBits(value, short, width, 0xFFFFFFFF >> (32 - width));
                    value |= msb;
                    ((unsigned short *)block)[index] = GetBit(word) ? -value : value;
                    *entry = 0;
                    break;
                }
                }
            }
            entry++;
        }
    }

    if (planes) {
        entry = first;
        while (entry < last) {
            unsigned char index = *entry;
            unsigned int word;

            if (index && GetBit(word)) {
                switch (index & 3) {
                case 0:
                    index >>= 2;
                    *entry = ((index + 4) << 2) + 1;
                    goto four_units;
                case 1:
                    index >>= 2;
                    *entry = (index << 2) + 2;
                    *last++ = ((index + 4) << 2) + 2;
                    *last++ = ((index + 8) << 2) + 2;
                    *last++ = ((index + 12) << 2) + 2;
                    continue;
                case 2:
                    index >>= 2;
                    *entry++ = 0;
                four_units:
                    ReadUnit();
                    index++;
                    ReadUnit();
                    index++;
                    ReadUnit();
                    index++;
                    ReadUnit();
                    continue;
                case 3:
                    index >>= 2;
                    ((unsigned short *)block)[index] = GetBit(word) ? -1 : 1;
                    *entry = 0;
                    break;
                }
            }
            entry++;
        }
    }

    stream->bitlen = bitlen;
    stream->bits = bits;
    stream->cur = cur;

    ((unsigned short *)out)[1] = ((unsigned short *)block)[1];
    out[1] = ((unsigned int *)block)[2];
    out[2] = ((unsigned int *)block)[4];
    out[3] = ((unsigned int *)block)[6];
    out[4] = ((unsigned int *)block)[1];
    out[5] = ((unsigned int *)block)[3];
    out[6] = ((unsigned int *)block)[5];
    out[7] = ((unsigned int *)block)[7];
    out[8] = ((unsigned int *)block)[12];
    out[9] = ((unsigned int *)block)[22];
    out[10] = ((unsigned int *)block)[8];
    out[11] = ((unsigned int *)block)[10];
    out[12] = ((unsigned int *)block)[13];
    out[13] = ((unsigned int *)block)[23];
    out[14] = ((unsigned int *)block)[9];
    out[15] = ((unsigned int *)block)[11];
    out[16] = ((unsigned int *)block)[14];
    out[17] = ((unsigned int *)block)[16];
    out[18] = ((unsigned int *)block)[24];
    out[19] = ((unsigned int *)block)[26];
    out[20] = ((unsigned int *)block)[15];
    out[21] = ((unsigned int *)block)[17];
    out[22] = ((unsigned int *)block)[25];
    out[23] = ((unsigned int *)block)[27];
    out[24] = ((unsigned int *)block)[18];
    out[25] = ((unsigned int *)block)[20];
    out[26] = ((unsigned int *)block)[28];
    out[27] = ((unsigned int *)block)[30];
    out[28] = ((unsigned int *)block)[19];
    out[29] = ((unsigned int *)block)[21];
    out[30] = ((unsigned int *)block)[29];
    out[31] = ((unsigned int *)block)[31];
}
