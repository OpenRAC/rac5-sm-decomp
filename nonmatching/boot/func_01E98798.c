/* USA SCUS_976.15, 0x01E98798, 80-byte body.
 * Boot placement of the accepted FRONTEND_025908 signed LEB128 decoder. The
 * shift expressions retain the measured EE compiler behavior.
 */
unsigned char *func_01E98798(unsigned char *p, unsigned int *out)
{
    unsigned int shift = 0;
    unsigned int value = 0;
    unsigned char b;

    do {
        b = *p++;
        value |= (unsigned int)(b & 0x7F) << shift;
        shift += 7;
    } while (b & 0x80);

    if (shift < 0x20) {
        if (b & 0x40)
            value |= -1 << shift;
    }
    *out = value;
    return p;
}
