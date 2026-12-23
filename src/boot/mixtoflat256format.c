/* RAC5 role
 * Symbol: mixtoflat256format
 * Name: mixtoflat256format
 * Kind: recovered
 * Subsystem: RAD sound / Mixing
 * Confidence: high
 * Behavior: Adds 256 mixed stereo samples to a 16-bit buffer whose first 256
 *   samples are the left channel and whose next 256 are the right one. The
 *   mixed values have 11 more fraction bits, and the sums are limited to plus
 *   and minus 32767.
 * Evidence: The boot symbol table names this address. The two write
 *   positions are 512 bytes apart, the input is read in pairs of words, and
 *   the limits are 32767 shifted left by 11 bits.
 * Scope: SCUS_976.15, BOOT 0x01EB2870, one placement
 */

/* USA boot 0x01EB2870, 172 bytes. */
#define SATURATE(sample) ((sample) > 0x3FFF7FF ? 32767 : (sample) <= -0x3FFF800 ? -32767 : (sample) >> 11)

void mixtoflat256format(short *out, const int *mix)
{
    short *left = out;
    short *right = out + 256;
    int i;

    for (i = 0; i < 256; i++) {
        int left_sample = (*left << 11) + mix[0];
        int right_sample;

        *left++ = SATURATE(left_sample);
        right_sample = (*right << 11) + mix[1];
        *right++ = SATURATE(right_sample);
        mix += 2;
    }
}
