/* RAC5 role
 * Symbol: BinkAudioDecompress
 * Name: BinkAudioDecompress
 * Kind: recovered
 * Subsystem: Bink / Audio
 * Confidence: high
 * Behavior: Decodes one block of Bink audio into the sample buffer of the
 *   decoder. Except for the first block it cross-fades the start of the block
 *   with the saved tail of the previous one, then saves the new tail. It
 *   optionally returns the sample pointer, the number of usable bytes and the
 *   address after the consumed input.
 * Evidence: func_01EB2F30 decodes the block and returns the number of bytes
 *   used, radmemcpy saves the overlap. The boot symbol table names this
 *   address; the meaning of the flags word is not known.
 * Scope: SCUS_976.15, BOOT 0x01EB3710, one placement
 */

/* USA boot 0x01EB3710, 320 bytes. */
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

        if (i < length) {
            short *old = decoder->overlap;
            short *current = decoder->samples;

            do {
                *current = (*current * i + *old * (length - i)) / length;
                ++current;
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
