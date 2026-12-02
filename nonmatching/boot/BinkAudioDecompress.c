/* USA boot BinkAudioDecompress (320 body bytes).
 * Isolated gnu-ee-trial link gives 336 bytes and 53 differing words.
 * The first differing word starts at byte 116.
 * Test a measured division route without the zero-divisor guard and recheck the overlap loop.
 */
struct BinkAudioDecoder {
    unsigned int transform_size;
    float inverse_scale;
    unsigned int output_bytes;
    unsigned int overlap_bytes;
    unsigned int channels;
    short *samples;
    int first_block;
    unsigned int band_count;
    unsigned int *bands;
    void *transform;
    void *transform_tables;
    short *overlap;
    unsigned int flags;
};

extern unsigned int func_01EB2F30(unsigned int, float, unsigned int,
                                 unsigned int, void *, void *, short *,
                                 const unsigned char *, unsigned int,
                                 unsigned int *);
extern void radmemcpy(void *, const void *, unsigned int);

void BinkAudioDecompress(struct BinkAudioDecoder *decoder, short **samples,
                         unsigned int *bytes, const unsigned char *input,
                         const unsigned char **next_input)
{
    unsigned int used = func_01EB2F30(decoder->transform_size,
        decoder->inverse_scale, decoder->channels, decoder->flags,
        decoder->transform, decoder->transform_tables, decoder->samples,
        input, decoder->band_count, decoder->bands);

    if (decoder->first_block) {
        decoder->first_block = 0;
    } else {
        unsigned int length = decoder->overlap_bytes >> 1;
        unsigned int i = 0;

        if (length) {
            short *old = decoder->overlap;
            short *current = decoder->samples;

            do {
                unsigned int mixed = *current * i + *old * (length - i);
                *current++ = mixed / length;
                ++old;
            } while (++i < length);
        }
    }

    radmemcpy(decoder->overlap, (unsigned char *)decoder->samples
        + (decoder->output_bytes - decoder->overlap_bytes), decoder->overlap_bytes);
    if (bytes)
        *bytes = decoder->output_bytes - decoder->overlap_bytes;
    if (samples)
        *samples = decoder->samples;
    if (next_input)
        *next_input = input + used;
}
