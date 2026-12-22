/* RAC5 role
 * Symbol: UTIL_32bitStringHash__FPCc
 * Name: UTIL_32bitStringHash
 * Kind: recovered
 * Subsystem: Utilities / Hashing
 * Confidence: high
 * Behavior: Hashes a string to 32 bits. Starts from its length, rotates the
 *   value by four bits and combines one character at a time, then folds the
 *   upper bits into the lower ones.
 * Evidence: The boot symbol table names this address. The result is masked with
 *   all ones, which has no effect.
 * Scope: SCUS_976.15, BOOT 0x01E8B328, one placement
 */

/* USA boot 0x01E8B328, 120 bytes. The mask is a constant local, as the retail
 * code loads it before the loop.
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
