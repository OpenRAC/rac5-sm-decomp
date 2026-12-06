/* USA boot. Pinned GNU links 160 of 160 bytes with 38 differing words, starting at +0x0.
   Revisit argument lifetimes across the range checks and the two gain products. */
/* Calculate the two mix gains for the active fixed-point sample format. */
typedef struct {
    unsigned int private_words[4];
    unsigned int left;
    unsigned int right;
    unsigned int flags;
} MixVolume;

void set_mix_volume(MixVolume *mix, unsigned int gain, unsigned int position)
{
    unsigned int bits = 19;
    unsigned int shift;
    unsigned int left;
    unsigned int right;

    if (mix->left >= 0x7FFF && gain <= 0x8001 &&
        position >= 0x7FFF && position <= 0x10000) {
        mix->flags &= ~8u;
        return;
    }
    left = gain * (0x10000u - position);
    right = gain * position;
    if (mix->flags & 1)
        bits = 11;
    shift = 31 - bits;
    mix->flags |= 8;
    mix->left = left >> shift;
    mix->right = right >> shift;
}
