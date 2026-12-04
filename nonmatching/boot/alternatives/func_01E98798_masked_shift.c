/* USA SCUS_976.15, 0x01E98798, 80-byte body.
 * This explicitly masked shift remains defined for overlong inputs.
 * Pinned GNU EE, -O2 -G0, pinned assembler and independent SN link produce
 * 100 bytes with first difference +0x00. Reopen when a measured compiler
 * form removes the redundant hardware shift mask without losing this
 * property.
 */
/* Read a signed LEB128 value into a 32-bit word and return the next byte. */
const unsigned char *func_01E98798(const unsigned char *p, unsigned int *value)
{
    unsigned int shift = 0;
    unsigned int bits = 0;
    unsigned int byte;

    do {
        byte = *p++;
        /* R5900 word shifts wrap the count for overlong encodings. */
        bits |= (byte & 0x7fu) << (shift & 31u);
        shift += 7;
    } while (byte & 0x80u);

    if (shift < 32 && (byte & 0x40u))
        bits |= ~0u << shift;
    *value = bits;
    return p;
}
