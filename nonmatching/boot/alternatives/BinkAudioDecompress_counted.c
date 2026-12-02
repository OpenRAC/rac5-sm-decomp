/* Alternative for USA boot BinkAudioDecompress.
 * The counted overlap loop gives 54 differing words in a 336-byte link with the gnu-ee-trial route, first at byte 116.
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
        unsigned int i;
        short *old = decoder->overlap;
        short *current = decoder->samples;

        for (i = 0; i < length; ++i, ++old, ++current) {
            unsigned int mixed = *current * i + *old * (length - i);
            *current = mixed / length;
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
