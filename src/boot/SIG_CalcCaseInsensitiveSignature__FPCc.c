/* RAC5 role
 * Symbol: SIG_CalcCaseInsensitiveSignature__FPCc
 * Name: SIG_CalcCaseInsensitiveSignature
 * Kind: recovered
 * Subsystem: Assets / Signatures
 * Confidence: high
 * Behavior: Computes the table-driven CRC32 of a zero-terminated string.
 *   Lower-case letters count as upper case and a slash counts as a backslash.
 *   A null pointer returns 0.
 * Evidence: The update step and g_signatureTable are the same as in the
 *   sibling SIG_CalcSignature__FPCci. After a separator the code looks past
 *   the following separators but does not use the result, so repeated
 *   separators are still hashed.
 * Scope: SCUS_976.15, BOOT 0x01E8D2E8, one placement
 */

/* USA boot 0x01E8D2E8, 216 bytes. */
extern unsigned int g_signatureTable[];

unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const unsigned char *text) {
    unsigned int crc;

    if (text == 0) {
        return 0;
    }
    crc = 0xFFFFFFFFU;
    while (*text) {
        unsigned char character;
        const unsigned char *next = text;

        if (*text == '/' || *text == '\\') {
            unsigned char following;

            do {
                following = *++next;
            } while (following == '/' || following == '\\');
        }
        character = *text;
        if (character >= 'a' && character <= 'z') {
            character -= 'a' - 'A';
        }
        if (character == '/') {
            character = '\\';
        }
        crc = (crc >> 8) ^ g_signatureTable[character ^ (crc & 0xFF)];
        text++;
    }
    return ~crc;
}
