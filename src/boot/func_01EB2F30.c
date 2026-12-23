/* RAC5 role
 * Symbol: func_01EB2F30
 * Name: DecodeAudioFrame
 * Kind: descriptive
 * Subsystem: Bink / Audio
 * Confidence: high
 * Behavior: Decodes one block of compressed audio: reads the scales of the
 *   bands and the quantized values from the bit stream, applies the inverse
 *   transform and writes 16-bit samples, interleaved for two channels. Values
 *   outside the 16-bit range are clamped. Returns the number of bytes read.
 * Evidence: BinkAudioDecompress calls it for each block with the scale, the
 *   band table and the work areas that BinkAudioDecompressOpen prepares.
 *   func_01EB2BD0 reads the values, ddct and rdft are the two transforms.
 * Scope: SCUS_976.15, BOOT 0x01EB2F30, one placement
 */

/* USA boot 0x01EB2F30, 1264 bytes. The conversion to 16-bit samples uses the
 * multimedia instructions, most of them through builtin functions.
 */
typedef unsigned int u128 __attribute__((mode(TI)));
typedef u128 Quad;

typedef struct {
    unsigned int bits;
    const unsigned int *cur;
    unsigned int bitlen;
    const unsigned int *start;
} VarBits;

extern const float D_01EFC250[256];         /* scale of a band */
extern const float D_01EFC650[32];          /* powers of two */
extern void func_01EB2BD0(float *values, unsigned int count, VarBits *stream, const float *scales,
                          const unsigned int *bands);
extern void ddct(int count, int direction, float *data, int *work, float *weights);
extern void rdft(int count, int direction, float *data, int *work, float *weights);

/* The two words high and low side by side in the low half of a quadword. */
static __inline__ u128 pextlw_asm(int high, int low)
{
    u128 result;

    /* FAKEMATCH: one multimedia operation on two words. The builtin function of the compiler takes quadwords and copies
     * each word first; retail has no copy. */
    __asm__("pextlw %0, %1, %2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

/* The low halfwords of the four words, packed into the low half. */
static __inline__ u128 ppach_asm(u128 value)
{
    u128 result;

    /* FAKEMATCH: one multimedia operation with a zero operand. The builtin function of the compiler clears a register
     * for the zero; retail names $0. */
    __asm__("ppach %0, $0, %1" : "=r"(result) : "r"(value));
    return result;
}

/* Reads len bits of the stream; mask has the low len bits set. */
#define GetBits(value, type, stream, len, mask) \
{ \
    if ((stream).bitlen >= (len)) { \
        value = (type)((stream).bits & (mask)); \
        (stream).bits >>= (len); \
        (stream).bitlen -= (len); \
    } else { \
        unsigned int next = *(stream).cur; \
        value = (type)(((stream).bits | (next << (stream).bitlen)) & (mask)); \
        (stream).bits = next >> ((len) - (stream).bitlen); \
        (stream).bitlen = (stream).bitlen + 32 - (len); \
        (stream).cur++; \
    } \
}

/* Reads a float with a 5-bit exponent, a 23-bit mantissa and a sign. */
#define GetFloat(result, stream) \
{ \
    float number; \
    GetBits(i, unsigned int, stream, 29, 0x1FFFFFFF); \
    number = (float)(int)((i & ~0x10000000) >> 5) * D_01EFC650[i & 31]; \
    if (i & 0x10000000) \
        number = -number; \
    result = number; \
}

unsigned int func_01EB2F30(unsigned int count, float scale, unsigned int channels, unsigned int flags,
                           void *work, void *weights, short *samples, const unsigned char *input,
                           unsigned int band_count, unsigned int *bands)
{
    float scales[25];
    VarBits stream;
    float values[4096];
    float *data;
    unsigned int channel;
    unsigned int i;                         /* packed number, then band */

    stream.start = (const unsigned int *)input;
    stream.cur = (const unsigned int *)input;
    stream.bitlen = 0;
    stream.bits = 0;
    if (flags & 1) {
        unsigned int skipped;

        GetBits(skipped, unsigned int, stream, 2, 3);
    }

    data = values;
    for (channel = 0; channel < channels; channel++) {
        GetFloat(data[0], stream);
        GetFloat(data[1], stream);
        for (i = 0; i < band_count; i++) {
            unsigned int index;

            GetBits(index, unsigned int, stream, 8, 255);
            scales[i] = D_01EFC250[index];
        }
        func_01EB2BD0(data, count, &stream, scales, bands);
        if (flags & 1)
            ddct(count, 1, data, work, weights);
        else
            rdft(count, -1, data, work, weights);
        data += count;
    }

    if (channels == 1) {
        const float *from = values;
        long *out = (long *)samples;
        Quad low = 0xFFFF8000FFFF8000FFFF8000FFFF8000;
        Quad high = 0x00007FFF00007FFF00007FFF00007FFF;

        unsigned int left;

        for (left = count; left; left -= 4) {
            int sample1 = from[1] * scale;
            int sample0 = from[0] * scale;
            int sample3 = from[3] * scale;
            int sample2 = from[2] * scale;
            Quad all;

            all = __builtin_pcpyld(pextlw_asm(sample3, sample2), pextlw_asm(sample1, sample0));
            all = __builtin_pminw(all, high);
            all = __builtin_pmaxw(all, low);
            *out++ = ppach_asm(all);
            from += 4;
        }
    } else {
        const float *from = values;
        long *out = (long *)samples;
        Quad low = 0xFFFF8000FFFF8000FFFF8000FFFF8000;
        Quad high = 0x00007FFF00007FFF00007FFF00007FFF;

        unsigned int left;

        for (left = count; left; left -= 2) {
            int left1 = from[1] * scale;
            int left0 = from[0] * scale;
            int right1 = from[count + 1] * scale;
            int right0 = from[count] * scale;
            Quad all;

            all = __builtin_pextlw(pextlw_asm(right1, right0), pextlw_asm(left1, left0));
            all = __builtin_pminw(all, high);
            all = __builtin_pmaxw(all, low);
            *out++ = ppach_asm(all);
            from += 2;
        }
    }

    stream.bitlen = 0;
    return (((const unsigned char *)stream.cur - (const unsigned char *)stream.start) * 8 - stream.bitlen) / 8;
}
