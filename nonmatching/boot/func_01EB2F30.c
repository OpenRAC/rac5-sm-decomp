/* USA boot 0x01EB2F30. Independently recovered transform-audio decode and PCM output.
 * The pinned isolated SN link emits 1264 bytes with 294 differing words.
 * The first difference is +0xC in the save schedule. The PCM conversion uses
 * scalar clipping and stores. Reopen with a compiler-supported packed saturating
 * conversion that preserves four-sample lane order in both output paths.
 */
typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int available;
    const unsigned int *start;
} AudioBitReader;

extern const float D_01EFC250[];
extern const float D_01EFC650[];
extern void func_01EB2BD0(float *coefficients, unsigned int count, AudioBitReader *reader,
                          const float *bands, const unsigned int *band_edges);
extern void ddct(int count, int direction, float *data, int *work, float *weights);
extern void rdft(int count, int direction, float *data, int *work, float *weights);

static inline unsigned int read_bits(AudioBitReader *reader, unsigned int count)
{
    unsigned int bits = reader->bits;
    unsigned int available = reader->available;

    if (available >= count) {
        reader->available = available - count;
        reader->bits = bits >> count;
    } else {
        unsigned int word = *reader->next++;
        reader->available = available + (32 - count);
        reader->bits = word >> (count - available);
        bits |= word << available;
    }
    return bits & ((1u << count) - 1);
}

static inline float read_coefficient(AudioBitReader *reader)
{
    unsigned int bits = read_bits(reader, 29);
    float value = (float)(int)((bits & ~0x10000000u) >> 5) * D_01EFC650[bits & 31];
    return bits & 0x10000000u ? -value : value;
}

static inline short to_pcm(float sample, float scale)
{
    int value = (int)(sample * scale);

    if (value > 32767)
        value = 32767;
    if (value < -32768)
        value = -32768;
    return (short)value;
}

unsigned int func_01EB2F30(unsigned int count, unsigned int channels, unsigned int flags,
                            int *work, float *weights, short *output,
                            const unsigned int *input, unsigned int band_count,
                            const unsigned int *band_edges, float scale)
{
    float bands[28];
    AudioBitReader reader;
    float samples[4096];
    unsigned int channel;
    unsigned int i;
    float *coefficients = samples;

    reader.start = input;
    reader.next = input;
    reader.available = 0;
    reader.bits = 0;
    if (flags & 1) {
        reader.bits = *reader.next++ >> 2;
        reader.available = 30;
    }

    for (channel = 0; channel < channels; ++channel) {
        coefficients[0] = read_coefficient(&reader);
        coefficients[1] = read_coefficient(&reader);
        for (i = 0; i < band_count; ++i)
            bands[i] = D_01EFC250[read_bits(&reader, 8)];

        func_01EB2BD0(coefficients, count, &reader, bands, band_edges);
        if (flags & 1)
            ddct(count, 1, coefficients, work, weights);
        else
            rdft(count, -1, coefficients, work, weights);
        coefficients += count;
    }

    if (channels == 1) {
        for (i = 0; i != count; i += 4) {
            output[0] = to_pcm(samples[i], scale);
            output[1] = to_pcm(samples[i + 1], scale);
            output[2] = to_pcm(samples[i + 2], scale);
            output[3] = to_pcm(samples[i + 3], scale);
            output += 4;
        }
    } else {
        for (i = 0; i != count; i += 2) {
            output[0] = to_pcm(samples[i], scale);
            output[1] = to_pcm(samples[count + i], scale);
            output[2] = to_pcm(samples[i + 1], scale);
            output[3] = to_pcm(samples[count + i + 1], scale);
            output += 4;
        }
    }

    reader.available = 0;
    return ((unsigned int)(reader.next - reader.start) * 4) & 0x1fffffff;
}
