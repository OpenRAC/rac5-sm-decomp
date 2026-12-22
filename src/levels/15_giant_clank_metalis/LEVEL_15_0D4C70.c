/* RAC5 role
 * Symbol: func_0D4C70
 * Name: ContinuePathHash
 * Kind: descriptive
 * Subsystem: Resources / Name hash
 * Confidence: high
 * Behavior: Continues a CRC32 over a null-terminated string, with lower-case
 *   letters folded to upper case and slashes turned into backslashes, and
 *   returns the new value. A second cursor skips over a run of separators, but
 *   its result is not used, so every separator enters the CRC.
 * Evidence: The table D_0016B8C0 is indexed with the low byte of the running
 *   value, and the value is inverted on entry and on return, so that calls can
 *   be chained. The only known caller hashes a formatted name with it.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D4C70, LEVEL_21.REL + 0x0D4C70; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0D4C70 */
extern unsigned int D_0016B8C0[];

unsigned int func_0D4C70(unsigned int crc, const unsigned char *text)
{
    crc = ~crc;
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
        crc = (crc >> 8) ^ D_0016B8C0[ch ^ (crc & 0xFF)];
        text++;
    }
    return ~crc;
}
