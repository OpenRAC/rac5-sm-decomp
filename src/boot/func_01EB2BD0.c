/* RAC5 role
 * Symbol: func_01EB2BD0
 * Name: DecodeBands
 * Kind: descriptive
 * Subsystem: Bink / Audio
 * Confidence: high
 * Behavior: Decodes the frequency values of one audio block from a bit
 *   stream. The values come in runs; each run has a bit width of 0 to 15, and
 *   a width of 0 leaves zeros. The other values are read with that width and a
 *   sign bit and multiplied by the scale of their band. Stores the stream
 *   position back at the end.
 * Evidence: The block decoder at 0x01EB2F30 calls it with the band scales
 *   and the band limits. D_01EFC1D8 holds the run lengths in groups of eight
 *   values, and radmemset clears the empty runs.
 * Scope: SCUS_976.15, BOOT 0x01EB2BD0, one placement
 */

/* USA boot 0x01EB2BD0, 864 bytes. */
typedef struct {
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;
} VarBits;

extern const unsigned char D_01EFC1D8[16];  /* run lengths in groups of eight values */
extern void radmemset(void *target, int value, unsigned int bytes);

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

/* Takes the scale of the next band. */
#define NextBand() \
{ \
    scale = scales[band]; \
    negative_scale = -scale; \
    band++; \
}

void func_01EB2BD0(float *values, unsigned int count, VarBits *stream, const float *scales,
                   const unsigned int *bands)
{
    float *out;
    float scale = 0.0f;
    float negative_scale = 0.0f;
    unsigned int band = 0;
    unsigned int position;
    unsigned int end;
    unsigned int width;
    unsigned int value;
    unsigned int word;
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;

    cur = stream->cur;
    bits = stream->bits;
    bitlen = stream->bitlen;

    while (bands[band] * 2 < 2)
        NextBand();
    out = values + 2;
    position = 2;
    while (position < count) {
        if (GetBit(word)) {
            GetBits(end, unsigned int, 4, 15);
            end = position + D_01EFC1D8[end] * 8;
        } else {
            end = position + 8;
        }
        if (end > count)
            end = count;
        GetBits(width, unsigned int, 4, 15);
        if (width == 0) {
            word = end - position;          /* number of words that stay zero */
            radmemset(out, 0, word * 4);
            out += word;
            position = end;
            while (bands[band] * 2 < position)
                NextBand();
        } else {
            while (position < end) {
                if (position == bands[band] * 2)
                    NextBand();
                GetBits(value, unsigned int, width, 0xFFFFFFFF >> (32 - width));
                if (value) {
                    float sample = (int)value;

                    *out++ = GetBit(word) ? sample * negative_scale : sample * scale;
                } else {
                    *out++ = 0.0f;
                }
                position++;
            }
        }
    }

    stream->cur = cur;
    stream->bits = bits;
    stream->bitlen = bitlen;
}
