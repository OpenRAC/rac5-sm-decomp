/* RAC5 role
 * Symbol: init_mix_info
 * Name: init_mix_info
 * Kind: recovered
 * Subsystem: RAD sound / Mixing
 * Confidence: high
 * Behavior: Prepares the step values for mixing a stream into an output of
 *   another rate. Computes the size of one input frame, the whole and
 *   fractional input steps for each output frame, and flags for the channel
 *   and sample formats.
 * Evidence: The boot symbol table names this address and mixtoflat256format
 *   calls it. mult64anddiv scales the fraction to 31 bits. The flags are 4 for
 *   stereo input, 2 for stereo output and 1 for samples above 8 bits.
 * Scope: SCUS_976.15, BOOT 0x01EBACE0, one placement
 */

/* USA boot 0x01EBACE0, 264 bytes. A small inline predicate decides between
 * mono and stereo input.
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

static __inline__ int is_mono(unsigned int channels)
{
    if (channels < 2)
        return 1;
    return 0;
}

void init_mix_info(MixInfo *mix, unsigned int output_rate,
                   unsigned int input_rate, unsigned int output_channels,
                   unsigned int input_channels, unsigned int input_bits)
{
    unsigned int sample_size = is_mono(input_channels) ? 1 : 2;
    unsigned int flags;

    if (input_bits >= 9)
        sample_size <<= 1;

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

    mix->fraction_even = mix->fraction & ~1u;
    flags = is_mono(input_channels) ? 0 : 4;
    if (output_channels >= 2)
        flags |= 2;
    if (input_bits >= 9)
        flags |= 1;
    mix->flags = flags;
}
