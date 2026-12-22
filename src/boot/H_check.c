/* RAC5 role
 * Symbol: H_check
 * Name: CompareServerSignature
 * Kind: descriptive
 * Subsystem: File I/O / Version check
 * Confidence: medium
 * Behavior: Compares the signature reported by the file server with the
 *   built-in one and with an alternate one. Returns 0 when any two of the
 *   three agree and 1 otherwise.
 * Evidence: sceOpen calls this body and refuses to continue on a nonzero
 *   result. func_01ED7F98 makes the same check for the module loader with its
 *   own reply buffer. The name H_check comes from earlier work, not from the
 *   boot symbol table.
 * Scope: SCUS_976.15, BOOT 0x01ED5680, one placement
 */

/* USA boot 0x01ED5680, 140 bytes. Compare the reported signature with the two
 * accepted ones.
 */
extern const char D_01FE7068[];
extern const char D_01EFEF3C[];
extern const char *D_01EFEFF0;
extern int memcmp(const void *a, const void *b, unsigned int size);

int H_check(void) {
    const char *reserved = D_01EFEF3C;
    const char *requested = D_01FE7068;
    int result = 0;
    if (memcmp(requested, reserved, 4) != 0) {
        if (memcmp(requested, D_01EFEFF0, 4) != 0) {
            result = memcmp(reserved, D_01EFEFF0, 4) != 0;
        }
    }
    return result;
}
