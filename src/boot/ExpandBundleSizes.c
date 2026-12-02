/*
 * USA boot [0x01EA97D0, 0x01EA9860).
 * The isolated SN link reproduces all 144 bytes with the pinned GNU compiler
 * and assembler at -O2 -G0. Complete boot qualification is pending.
 * BinkOpen uses the nine results as independent allocation sizes.
 */
static inline unsigned int padded_size(unsigned int size, unsigned int overhead)
{
    return (size + overhead + 3u) & ~3u;
}

void ExpandBundleSizes(unsigned int sizes[9], unsigned int size)
{
    unsigned int eighth = size >> 3;

    sizes[0] = padded_size(eighth, 0x200u);
    sizes[1] = padded_size(size >> 4, 0x200u);
    sizes[2] = padded_size((eighth << 9) >> 3, 0x200u);
    sizes[3] = padded_size((eighth << 6) >> 3, 0x200u);
    sizes[4] = sizes[0];
    sizes[5] = sizes[0];
    sizes[6] = padded_size((eighth << 4) >> 3, 0x400u);
    sizes[7] = sizes[6];
    sizes[8] = padded_size(((eighth * 48u) << 3) >> 3, 0x200u);
}
