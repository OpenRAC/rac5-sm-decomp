/* Convert a scratchpad source address to the DMA address form. */
int CheckAddress(int address) {
    unsigned int bits = (unsigned int)address;
    if ((bits >> 28) == 7) {
        bits &= 0x0FFFFFFFu;
        bits |= 0x80000000u;
    }
    return (int)bits;
}
