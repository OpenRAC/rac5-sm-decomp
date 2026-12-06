/* USA bounded byte scan with a shared early exit. Pinned GNU EE links
 * 128 of 136 bytes at all fifteen placements, with 17 differing words
 * from +0x04. The alternative keeps the byte return and caps the scan
 * at 128. Reopen with the original preheader and saved-limit lifetime.
 * No matching credit.
 */
extern unsigned char func_134E78(char *value, unsigned int kind);

unsigned char func_134EE0(char *base, unsigned int count)
{
    unsigned int limit, i;
    unsigned int result;
    limit = 0x80;
    if (count < 0x81) limit = count;
    if (limit == 1)
        return 1;
    result = 0;
    for (i = 0; i < limit; ++i) {
        if (func_134E78(base + i, 2) != 0)
            break;
        ++result;
    }
    return result;
}
