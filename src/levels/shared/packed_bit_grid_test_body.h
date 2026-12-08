    int flip, shift, index;

    unsigned char *grid;
    unsigned char mask, bits;
    if (BIT_GRID_AVAILABLE() == 0 || x > 512 || y > 512)
        return 0;
    flip = ~x;
    y <<= 6;
    shift = flip & 7;
    grid = BIT_GRID_BYTES;
    x >>= 3;
    index = y + x;
    grid += index;
    mask = (unsigned char)(1u << shift);
    bits = *grid;
    return (bits & mask) >> shift;
