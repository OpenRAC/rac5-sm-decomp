/* USA boot 0x01EBACE0, 264 bytes.
 * Measured 12 December 2026, pinned compiler, -mno-check-zero-division, GNU
 * assembler: 264 bytes, 64 of 66 words; first difference +0x18. No credit.
 * Remaining issue: GCC tests the channel count against the register that
 * holds 1, retail against the immediate 2, for the first sample size.
 * Sixty-four spellings of that choice, three inline helpers and other
 * types leave it unchanged.
 * Reopen with a reason for GCC to keep the immediate comparison.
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
    flags = input_channels < 2 ? 0 : 4;
    if (output_channels >= 2)
        flags |= 2;
    if (input_bits >= 9)
        flags |= 1;
    mix->flags = flags;
}
