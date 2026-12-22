/* RAC5 role
 * Symbol: func_0D4AD0
 * Name: HashPathStringExact
 * Kind: descriptive
 * Subsystem: Resources / Name hash
 * Confidence: high
 * Behavior: Computes a CRC-32 over a null-terminated string in which a slash
 *   counts as a backslash, and returns its complement. Letters are not folded.
 *   Returns 0 for a null pointer. A second cursor skips over a run of
 *   separators, but its result is not used, so every separator enters the CRC.
 * Evidence: The table D_0016B8C0 is indexed with the low byte of the running
 *   value, as in LEVEL_01_10F448, which is the same routine with letters
 *   folded to upper case. The caller passes a name of a record and compares
 *   the result with a stored hash.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D4AD0, LEVEL_21.REL + 0x0D4AD0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0D4AD0 */
extern unsigned int D_0016B8C0[];

#define IS_SEPARATOR(c) ((c) == '/' || (c) == '\\')

unsigned int func_0D4AD0(const unsigned char *path)
{
    unsigned int crc;
    const unsigned char *p;
    const unsigned char *next;

    if (path == 0) {
        return 0;
    }
    crc = 0xFFFFFFFF;
    for (p = path; *p != 0; p++) {
        next = p;
        if (IS_SEPARATOR(*next)) {
            do {
                next++;
            } while (IS_SEPARATOR(*next));
        }
        if (*p != '/') {
            crc = (crc >> 8) ^ D_0016B8C0[*p ^ (crc & 0xFF)];
        } else {
            crc = (crc >> 8) ^ D_0016B8C0['\\' ^ (crc & 0xFF)];
        }
    }
    return ~crc;
}
