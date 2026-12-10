/* USA boot UTIL_32bitStringHash, 120 body bytes.
 * Measured 10 December 2026: all 120 body bytes are exact after an isolated
 * SN link under pinned -O2 -G0 with the GNU assembler. The string is
 * indexed, and the mask is its own local declared between the length and
 * the hash. Rebuilt tools; unaccepted witness.
 */
extern unsigned int strlen(const char *s);

unsigned int UTIL_32bitStringHash__FPCc(const char *s) {
    unsigned int length = strlen(s);
    unsigned int mask = 0xFFFFFFFF;
    unsigned int hash = length;
    unsigned int i;

    for (i = 0; i < length; i++) {
        hash = ((hash << 4) ^ (hash >> 28)) ^ s[i];
    }
    return (hash ^ (hash >> 10) ^ (hash >> 20)) & mask;
}
