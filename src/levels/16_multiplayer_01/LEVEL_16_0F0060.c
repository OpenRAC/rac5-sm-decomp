/* RAC5 role
 * Symbol: func_0F0060
 * Name: HashPathString
 * Kind: descriptive
 * Subsystem: Resources / Name hash
 * Confidence: high
 * Behavior: Computes a CRC32 over a null-terminated string, with lower-case
 *   letters folded to upper case and slashes turned into backslashes. Returns
 *   0 for a null pointer. A second cursor skips over a run of separators, but
 *   its result is not used, so every separator enters the CRC.
 * Evidence: The table D_001CC000 is indexed with the low byte of the running
 *   value, as in SIG_CalcSignature. Level code passes resource and class names
 *   to the copies of this body and compares the results with stored keys.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0F0060; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0F0060 */
extern unsigned int D_001CC000[];

unsigned int func_0F0060(const unsigned char *text)
{
    unsigned int crc;

    if (text == 0)
        return 0;
    crc = 0xFFFFFFFF;
    while (*text) {
        unsigned char ch;
        const unsigned char *next;

        next = text;
        if (*text == '/' || *text == '\\') {
            do {
                next++;
            } while (*next == '/' || *next == '\\');
        }
        ch = *text;
        if (ch >= 'a' && ch <= 'z')
            ch -= 'a' - 'A';
        if (ch == '/')
            ch = '\\';
        crc = (crc >> 8) ^ D_001CC000[ch ^ (crc & 0xFF)];
        text++;
    }
    return ~crc;
}
