/* USA boot at 0x01EB2BD0. Isolated pinned/pinned link emitted 868 bytes for a 864-byte
 * retail body. 201 word positions differ, starting at +0x4.
 * Recover register lifetimes between the zero-run radmemset call and the per-band loop. The
 * scalar state form improves the linked comparison.
 */

/* Unpack bit-width runs and apply the scale for each coefficient band. */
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

extern const unsigned char D_01EFC1D8[16];
extern void radmemset(void *buffer, int fill, unsigned int bytes);

void func_01EB2BD0(float *samples, unsigned int count, BitReader *input,
                   const float *scales, const unsigned int *band_start)
{
    Word bits = input->bits;
    const Word *next = input->next;
    Word available = input->count;
    Word sign;
    float scale = 0.0f;
    float negative_scale = 0.0f;
    unsigned int band = 0;
    unsigned int i = 2;

    while (band_start[band] * 2U < 2) {
        scale = scales[band++];
        negative_scale = -scale;
    }

    while (i < count) {
        unsigned int end = i + 8;
        unsigned int width;
        TAKE_SIGN(sign);
        if (sign) {
            Word run;
            TAKE_BITS(run, 4);
            end = i + 8 * D_01EFC1D8[run];
        }
        if (count < end)
            end = count;
        TAKE_BITS(width, 4);

        if (width == 0) {
            radmemset(samples + i, 0, (end - i) * sizeof(*samples));
            i = end;
            while (band_start[band] * 2U < end) {
                scale = scales[band++];
                negative_scale = -scale;
            }
        } else {
            for (; i < end; i++) {
                unsigned int magnitude;
                if (i == band_start[band] * 2U) {
                    scale = scales[band++];
                    negative_scale = -scale;
                }
                TAKE_BITS(magnitude, width);
                if (magnitude == 0)
                    samples[i] = 0.0f;
                else {
                    TAKE_SIGN(sign);
                    if (sign)
                        samples[i] = (float)(int)magnitude * negative_scale;
                    else
                        samples[i] = (float)(int)magnitude * scale;
                }
            }
        }
    }
    input->count = available;
    input->next = next;
    input->bits = bits;
}
