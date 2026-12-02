/* USA boot 0x01E9AE08..0x01E9B00C. Apply one relocation to an instruction
 * or data word. The pinned GNU route (-O2 -G0) reproduces all 516 body
 * bytes at the isolated SN link. A zero alignment word follows the body.
 * Integration and anonymous-owner review are pending.
 */
int func_01E9AE08(void *site, unsigned int type, unsigned int value)
{
    unsigned int *word = site;
    unsigned short *half = site;

    switch (type) {
    case 2:
        *word = value;
        break;
    case 4:
        if ((*word & 0xfc00003fU) == 13)
            return 0;
        *word = (*word & 0xfc000000U) | ((value >> 2) & 0x03ffffffU);
        break;
    case 5:
        if ((*word & 0xfc00003fU) == 13)
            return 0;
        *half = (value + 0x8000U) >> 16;
        break;
    case 6:
        if ((*word & 0xfc00003fU) == 13)
            return 0;
        /* Fall through. */
    case 1:
        *half = value;
        break;
    case 119:
        *word = (*word & 0xffe0003fU) | ((value << 3) & 0x001fffc0U);
        break;
    case 120:
        *word = (*word & 0xfffff800U)
              | (((value - (unsigned int)site) >> 3) & 0x7ffU);
        break;
    case 121:
        *word = (*word & 0x8000000fU) | (value & 0x7ffffff0U);
        break;
    case 122:
        value >>= 4;
        *word = (*word & 0xfffff800U) | (value & 0x7ffU);
        break;
    case 123:
        value >>= 3;
        *word = (*word & 0xfe1ff800U)
              | (value & 0x7ffU) | ((value & 0x7800U) << 10);
        break;
    case 0:
        break;
    default:
        return 0;
    }
    return 1;
}
