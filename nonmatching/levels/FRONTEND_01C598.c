/* USA FRONTEND.REL at 0x01C598, 216 bytes.
 * Adapted from the retained boot SIG_CalcCaseInsensitiveSignature.
 * Pinned GCC and gnu-ee-trial link 216 bytes with 20 differing words at
 * FRONTEND. The first difference is at word +0x30. The other 20 sites also
 * need their local CRC table bindings. Reopen when the source or compiler
 * evidence explains the live ranges of the input and lookahead cursors.
 * No matching credit.
 */

extern unsigned int D_00109040[];

unsigned int func_01C598(const unsigned char *text)
{
    unsigned int crc;

    if (text == 0)
        return 0;
    crc = 0xFFFFFFFFU;
    while (*text) {
        unsigned char character;
        /* The lookahead cursor is discarded. Each separator enters the CRC. */
        if (*text == '/' || *text == '\\') {
            const unsigned char *p = text + 1;
            unsigned char c;
            do {
                c = *p++;
            } while (c == '/' || c == '\\');
        }
        character = *text;
        if (character >= 'a' && character <= 'z')
            character -= 'a' - 'A';
        if (character == '/')
            character = '\\';
        crc = (crc >> 8) ^ D_00109040[character ^ (crc & 0xFF)];
        text++;
    }
    return ~crc;
}
