/* USA LEVEL_15 / LEVEL_21, 0x0D4C70, 200-byte body.
 * Isolated SN link with pinned/gnu-ee-trial and -O2 -G0.
 * 200 linked bytes, 40 differing words, first difference +0x8.
 * Recover the separator scan and lookup live ranges, using the boot case-
 * insensitive signature as a control.
 */
extern unsigned int D_0016B8C0[];

unsigned int func_0D4C70(unsigned int seed, const unsigned char *text)
{
    unsigned int crc = ~seed;

    unsigned char character = *text;
    while (character) {
        if (character == '/' || character == '\\') {
            const unsigned char *scan = text;
            unsigned char next;
            do {
                next = *++scan;
            } while (next == '/' || next == '\\');
        }
        character = *text;
        if (character >= 'a' && character <= 'z')
            character -= 'a' - 'A';
        if (character == '/')
            character = '\\';
        crc = (crc >> 8) ^ D_0016B8C0[character ^ (crc & 0xff)];
        character = *++text;
    }
    return ~crc;
}
