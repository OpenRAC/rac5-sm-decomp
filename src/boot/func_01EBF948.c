/* RAC5 role
 * Symbol: func_01EBF948
 * Name: IsDiscPath
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Path test of the disc device. Returns 1 when the path starts
 *   with cdrom0: and 0 otherwise.
 * Evidence: cdvddrvRegisterDevice stores this address in the path test slot
 *   of the disc driver. strncmp compares seven characters with the string
 *   D_01F26198.
 * Scope: SCUS_976.15, BOOT 0x01EBF948, one placement
 */

/* USA boot 0x01EBF948, 40 bytes. */
extern int strncmp(const char *a, const char *b, unsigned int n);
extern const char D_01F26198[];   /* "cdrom0:" */

int func_01EBF948(const char *path)
{
    return strncmp(path, D_01F26198, 7) == 0;
}
