/* USA boot 01EBACE0.
 * Pinned -O2 -G0 links 272 of 264 bytes with 51 differing words, first at
 * +0x18.
 * The direct caller uses a positive 48000 Hz output rate. Retry with a
 * measured no-division-check boot route before revisiting the conditional
 * moves and flag stores.
 */
typedef struct {
    unsigned int initial_step;
    unsigned int whole_step;
    unsigned int fraction_even;
    unsigned int fraction;
    unsigned int volume[2];
    unsigned int flags;
} MixInfo;

extern unsigned int mult64anddiv(unsigned int multiplier, unsigned int value,
                                 unsigned int divisor);

void init_mix_info(MixInfo *mix, unsigned int output_rate,
                   unsigned int input_rate, unsigned int output_channels,
                   unsigned int input_channels, unsigned int input_bits)
{
    unsigned int sample_size = input_channels < 2 ? 1 : 2;
    unsigned int flags;

    if (input_bits >= 9)
        sample_size *= 2;

    if (output_rate < input_rate) {
        unsigned int frames = input_rate / output_rate;

        mix->whole_step = sample_size * frames;
        mix->fraction = mult64anddiv(0x80000000u,
                                      input_rate - frames * output_rate, output_rate);
        mix->initial_step = mix->whole_step + sample_size;
    } else {
        mix->initial_step = sample_size;
        mix->whole_step = 0;
        mix->fraction = mult64anddiv(0x80000000u, input_rate, output_rate);
    }

    flags = input_channels < 2 ? 0 : 4;
    if (output_channels >= 2)
        flags |= 2;
    if (input_bits >= 9)
        flags |= 1;

    mix->fraction_even = mix->fraction & ~1u;
    mix->flags = flags;
}
