/* RAC5 role
 * Symbol: func_01EC0C48
 * Name: IsCardPath
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Path test of the memory card device. Returns 1 when the path
 *   starts with mc00: or mc10: and 0 otherwise.
 * Evidence: mcdrvRegisterDevices stores this address in the path test slot
 *   of the memory card driver. strncmp compares five characters with
 *   D_01F26278 and D_01F26280. Multitap slots are not accepted.
 * Scope: SCUS_976.15, BOOT 0x01EC0C48, one placement
 */

/* USA boot 0x01EC0C48, 84 bytes. */
extern int strncmp(const char *a, const char *b, unsigned int n);
extern const char D_01F26278[];   /* "mc00:" */
extern const char D_01F26280[];   /* "mc10:" */

int func_01EC0C48(const char *path)
{
    if (strncmp(path, D_01F26278, 5) == 0 || strncmp(path, D_01F26280, 5) == 0)
        return 1;
    return 0;
}
