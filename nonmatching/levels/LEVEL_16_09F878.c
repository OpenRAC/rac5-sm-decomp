/* USA LEVEL_16:0x09F878. Tests whether a UCS-2 code unit has a byte mapping.
   Pinned build: 172/172 code bytes, 40 different words from +0x00, and 7 table differences.
   Revisit the common rejection block and the lifetimes of the high and low nibbles. */
int func_09F878(unsigned int character)
{
    unsigned int low;
    int supported = 1;

    character = (unsigned short)character;
    if (character == 0x2122)
        goto done;
    if (character >= 0x100)
        goto unsupported;

    low = character & 0xf;
    switch (character >> 4) {
    case 7:
        if (low == 15)
            supported = 0;
        break;
    case 10:
        switch (low) {
        case 0:
        case 6:
        case 8:
        case 10:
        case 11:
        case 12:
        case 15:
            goto unsupported;
        }
        break;
    case 11:
        if (low != 2 && low != 15)
            supported = 0;
        break;
    }
done:
    return supported;

unsupported:
    supported = 0;
    goto done;
}
