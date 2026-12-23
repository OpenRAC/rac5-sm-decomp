/* RAC5 role
 * Symbol: BinkAudioDecompressOpen
 * Name: BinkAudioDecompressOpen
 * Kind: recovered
 * Subsystem: Bink / Audio
 * Confidence: high
 * Behavior: Allocates and initializes the decoder of one audio track from
 *   the sample rate, the channel count and a flag word. Chooses a transform
 *   size of 2048, 1024 or 512 from the rate, folds the channels into the size
 *   when flag 1 is clear, allocates the record with its work areas in one
 *   block, and converts the band frequency table into transform bins. Returns
 *   the record, or 0 without memory.
 * Evidence: The boot symbol table names this address, and
 *   BinkAudioDecompressClose frees the record. pushmalloc and popmalloc build
 *   the shared allocation, D_01EFC1E8 holds 25 rising band limits, and
 *   BinkAudioDecompress reads the same fields. The meaning of flag 1 beyond
 *   the channel folding is not established.
 * Scope: SCUS_976.15, BOOT 0x01EB3420, one placement
 */

/* USA boot 0x01EB3420, 748 bytes. */
typedef struct {
    unsigned int transform_size;
    float inverse_scale;
    unsigned int buffer_size;
    unsigned int window_size;
    unsigned int channels;
    short *samples;
    unsigned int first_block;
    unsigned int band_count;
    unsigned int *bands;
    float *transform_work;
    void *transform_tables;
    short *overlap;
    unsigned int flags;
} BinkAudio;

extern const unsigned int D_01EFC1E8[25];   /* upper frequency of each band */
extern void pushmalloc(void *target, unsigned int bytes);
extern void *popmalloc(unsigned int bytes);
extern void radmemset(void *target, int value, unsigned int bytes);
extern float radfsqrt(float value);

BinkAudio *BinkAudioDecompressOpen(unsigned int rate, unsigned int channels, unsigned int flags)
{
    void *bands;
    float *transform_work;
    void *transform_tables;
    short *overlap;
    short *samples;
    BinkAudio *audio;
    unsigned int transform_size;
    unsigned int buffer_size;
    unsigned int half_rate;
    unsigned int half_transform;
    unsigned int band_count;
    unsigned int i;

    if (rate >= 44100)
        transform_size = 2048;
    else if (rate >= 22050)
        transform_size = 1024;
    else
        transform_size = 512;

    buffer_size = transform_size * channels * 2;
    if ((flags & 1) == 0) {
        rate *= channels;
        transform_size *= channels;
        channels = 1;
    }
    half_rate = (rate + 1) / 2;
    half_transform = transform_size / 2;

    for (i = 0; i < 25; i++) {
        if (D_01EFC1E8[i] >= half_rate)
            break;
    }
    band_count = i;

    pushmalloc(&bands, (band_count + 1) * 4);
    pushmalloc(&transform_work, ((int)radfsqrt((float)half_transform) + 2) * 4);
    if (flags & 1)
        pushmalloc(&transform_tables, transform_size * 5);
    else
        pushmalloc(&transform_tables, half_transform * 4 - 1);
    pushmalloc(&overlap, buffer_size / 2);
    pushmalloc(&samples, buffer_size);
    audio = popmalloc(sizeof(BinkAudio));
    if (audio == 0)
        return 0;

    radmemset(audio, 0, sizeof(BinkAudio));
    audio->transform_work = transform_work;
    audio->overlap = overlap;
    audio->bands = bands;
    audio->transform_tables = transform_tables;
    audio->samples = samples;
    audio->transform_size = transform_size;
    audio->buffer_size = buffer_size;
    audio->flags = flags;
    audio->channels = channels;
    audio->band_count = band_count;
    audio->window_size = buffer_size / 16;
    audio->inverse_scale = 2.0f / radfsqrt((float)transform_size);

    for (i = 0; i < band_count; i++) {
        audio->bands[i] = D_01EFC1E8[i] * half_transform / half_rate;
        if (audio->bands[i] == 0)
            audio->bands[i] = 1;
    }
    audio->bands[i] = half_transform;
    *(int *)audio->transform_work = 0;
    audio->first_block = 1;
    return audio;
}
