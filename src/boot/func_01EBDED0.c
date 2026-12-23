/* RAC5 role
 * Symbol: func_01EBDED0
 * Name: IsHardDiskPath
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Path test of the hard disk device. Returns 1 when the path
 *   starts with hdd0:, hdd1: or one of the mount points pfs0: to pfs3:, and 0
 *   otherwise.
 * Evidence: hdddrvRegisterDevice stores this address in the path test slot
 *   of the hard disk driver. strncmp compares with D_01F260D0, D_01F260D8 and
 *   the prefix that sprintf builds from D_01F260E0.
 * Scope: SCUS_976.15, BOOT 0x01EBDED0, one placement
 */

/* USA boot 0x01EBDED0, 172 bytes. */
extern int strncmp(const char *a, const char *b, unsigned int n);
extern unsigned int strlen(const char *);
extern int sprintf(char *destination, const char *format, ...);
extern const char D_01F260D0[];   /* "hdd0:" */
extern const char D_01F260D8[];   /* "hdd1:" */
extern const char D_01F260E0[];   /* "pfs%d:" */

int func_01EBDED0(const char *path)
{
    char prefix[16];
    int unit;

    if (strncmp(path, D_01F260D0, 5) == 0 || strncmp(path, D_01F260D8, 5) == 0)
        return 1;
    for (unit = 0; unit < 4; unit++) {
        sprintf(prefix, D_01F260E0, unit);
        if (strncmp(path, prefix, strlen(prefix)) == 0)
            return 1;
    }
    return 0;
}
