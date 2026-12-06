    unsigned int *block = (unsigned int *)(o + 0xc0);
    if (0.0f < *(float *)(o + 0x134)) {
        unsigned int value = block[6];
        short action = 3;
        if (MODE_RULES->mode == 2 ? (value & 0x4100) : (value & 0x4000)) {
            unsigned int current;
            *(short *)(o + 0x102) = action;
            current = block[6];
            if (MODE_RULES->mode == 2)
                current &= ~0x4100u;
            else
                current &= ~0x4000u;
            block[6] = current;
            return 1;
        }
        *(float *)(o + 0x134) -= 1.0f;
    }
    return 0;
