/* USA LEVEL_16:0x09F878. Narrow-input version of the character mapping test.
   The caller passes a zero-extended code unit. Review the original declaration
   before using this form in place of the accepted caller's unsigned-int contract.
   Pinned build: 172/172 code bytes, 39 different words from +0x04, and 7 table differences. */
int func_09F878(unsigned short character)
{
    unsigned int low;
    int supported = 1;

    low = character & 0xf;
    if (character == 0x2122)
        goto done;
    if (character >= 0x100)
        goto unsupported;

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
