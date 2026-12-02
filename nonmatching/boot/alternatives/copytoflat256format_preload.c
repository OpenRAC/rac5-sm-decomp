/* USA boot 01EB27E0.
 * Alternate source with the second sample loaded before the first output
 * store. Pinned -O2 -G0 links 140 bytes with 23 differing words, first at +0x0.
 * The promotion candidate would need the retail channel-cursor schedule.
 */
void copytoflat256format(short *destination, const int *source)
{
    short *right = destination + 256;
    int remaining = 255;

    do {
        int left_sample = source[0];
        short left_output = left_sample > 0x03FFF7FF ? 32767 :
            left_sample > -0x03FFF800 ? (unsigned int)left_sample >> 11 : -32767;
        int right_sample = source[1];

        *destination++ = left_output;
        *right++ = right_sample > 0x03FFF7FF ? 32767 :
            right_sample > -0x03FFF800 ? (unsigned int)right_sample >> 11 : -32767;
        source += 2;
    } while (--remaining >= 0);
}
