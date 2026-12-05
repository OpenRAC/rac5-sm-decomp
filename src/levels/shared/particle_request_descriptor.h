    int clamped;
    int field;
    unsigned int idle;
    unsigned int low;
    unsigned int word;

    idle = mode == 0;
    alternate ^= 1;
    if (variant == 4) {
        field = 9;
    } else {
        clamped = 3;
        if (variant < 3)
            clamped = variant;
        if (clamped < 0)
            clamped = 0;
        field = (alternate != 0 ? 23 : 19) - clamped;
    }
    word = ((unsigned int)field << 27) | (D_00297DC0[texture] << 16) |
           (idle << 15);
    low = ((unsigned int)mode << 6) | 0x7000;
    func_096948(descriptor, (word | low) | 5, (unsigned int)D_000E3D40,
                0x48, 0, -1, (unsigned int)D_000E3AE8);
