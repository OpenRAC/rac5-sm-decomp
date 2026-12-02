/*
 * USA boot interval [0x01EB3420, 0x01EB370C).
 * The isolated SN link with pinned emits 764 of 748 body bytes.
 * 167 word positions differ, starting at +0x44.
 * Review signedness and narrowing of the band table walk and confirm rate and
 * channel bounds at the caller.
 */

/* Allocate and initialize the Bink audio decoder and its work areas. */
struct BinkAudioDecoder {
    unsigned transform_size;
    float normalization;
    unsigned output_bytes;
    unsigned output_overlap;
    unsigned channels;
    void *sample_buffer;
    unsigned first_block;
    unsigned band_count;
    unsigned *band_bins;
    void *transform_work;
    void *coefficient_work;
    short *history;
    unsigned flags;
};

extern const unsigned D_01EFC1E8[25];
extern void pushmalloc(void **target, unsigned bytes);
extern void *popmalloc(unsigned bytes);
extern void radmemset(void *target, int value, unsigned bytes);
extern float radfsqrt(float value);

struct BinkAudioDecoder *BinkAudioDecompressOpen(unsigned rate,
                                                unsigned channels,
                                                unsigned flags)
{
    struct BinkAudioDecoder *decoder;
    void *bands;
    void *transform;
    void *coefficients;
    void *history;
    void *samples;
    unsigned transform_size;
    unsigned output_bytes;
    unsigned half_rate;
    unsigned half_transform;
    unsigned band;
    unsigned i;

    if (rate >= 44100) {
        transform_size = 2048;
    } else {
        transform_size = rate >= 22050 ? 1024 : 512;
    }
    output_bytes = 2 * (transform_size * channels);
    if ((flags & 1U) == 0) {
        rate *= channels;
        transform_size *= channels;
        channels = 1;
    }
    half_rate = (rate + 1U) >> 1;
    half_transform = transform_size >> 1;
    band = 0;
    while (band < 25 && D_01EFC1E8[band] < half_rate) {
        ++band;
    }

    pushmalloc(&bands, (band + 1) * sizeof(unsigned));
    pushmalloc(&transform, ((int)radfsqrt((float)half_transform) + 2) * 4U);
    if (flags & 1U) {
        pushmalloc(&coefficients, transform_size * 5);
    } else {
        pushmalloc(&coefficients, half_transform * 4 - 1);
    }
    pushmalloc(&history, output_bytes >> 1);
    pushmalloc(&samples, output_bytes);
    decoder = popmalloc(sizeof(*decoder));
    if (decoder == 0) {
        return 0;
    }

    radmemset(decoder, 0, sizeof(*decoder));
    decoder->history = history;
    decoder->band_bins = bands;
    decoder->coefficient_work = coefficients;
    decoder->sample_buffer = samples;
    decoder->transform_work = transform;
    decoder->channels = channels;
    decoder->flags = flags;
    decoder->band_count = band;
    decoder->output_overlap = output_bytes >> 4;
    decoder->transform_size = transform_size;
    decoder->output_bytes = output_bytes;
    decoder->normalization = 2.0f / radfsqrt((float)transform_size);
    for (i = 0; i < band; ++i) {
        unsigned bin = D_01EFC1E8[i] * half_transform / half_rate;
        decoder->band_bins[i] = bin;
        if (bin == 0) {
            decoder->band_bins[i] = 1;
        }
    }
    decoder->band_bins[i] = half_transform;
    *(unsigned *)decoder->transform_work = 0;
    decoder->first_block = 1;
    return decoder;
}
