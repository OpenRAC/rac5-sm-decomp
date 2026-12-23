/* RAC5 role
 * Symbol: func_01EBF890
 * Name: RebootIopFromDisc
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Turns a path into the disc form, upper case with backslashes and
 *   the suffix ;1, and reboots the I/O processor with that image. Returns the
 *   result.
 * Evidence: cdvddrvRegisterDevice stores this address in the reboot slot of
 *   the disc driver. The body calls sceSifRebootIop. func_01EBEC30 and
 *   func_01EBEC68 convert the copy to upper case and backslashes and
 *   D_01F26190 is the version suffix ;1.
 * Scope: SCUS_976.15, BOOT 0x01EBF890, one placement
 */

/* USA boot 0x01EBF890, 72 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int sceSifRebootIop(const char *img);
extern void func_01EBEC30(char *path);
extern void func_01EBEC68(signed char *path);
extern const char D_01F26190[];   /* ";1" */

int func_01EBF890(const char *image)
{
    char path[1024];

    strcpy(path, image);
    func_01EBEC30(path + 7);
    func_01EBEC68((signed char *)path);
    strcat(path, D_01F26190);
    return sceSifRebootIop(path);
}
