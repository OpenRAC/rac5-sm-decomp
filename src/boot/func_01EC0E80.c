/* RAC5 role
 * Symbol: func_01EC0E80
 * Name: IsHostPath
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Path test of the host device. Returns 1 when the path starts
 *   with host0: and 0 otherwise.
 * Evidence: hostdrvRegisterDevice stores this address in the path test slot
 *   of the host driver. strncmp compares six characters with the string
 *   D_01F262A0.
 * Scope: SCUS_976.15, BOOT 0x01EC0E80, one placement
 */

/* USA boot 0x01EC0E80, 40 bytes. */
extern int strncmp(const char *a, const char *b, unsigned int n);
extern const char D_01F262A0[];   /* "host0:" */

int func_01EC0E80(const char *path)
{
    return strncmp(path, D_01F262A0, 6) == 0;
}
