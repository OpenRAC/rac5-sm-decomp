/* RAC5 role
 * Symbol: func_01EBF7B0
 * Name: LoadDiscModule
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Turns a path into the disc form, upper case with backslashes and
 *   the suffix ;1, and loads that I/O processor module with an argument block.
 *   Returns the result.
 * Evidence: cdvddrvRegisterDevice stores this address in the module loading
 *   slot of the disc driver. The body calls sceSifLoadModule. func_01EBEC30
 *   and func_01EBEC68 convert the copy to upper case and backslashes and
 *   D_01F26190 is the version suffix ;1.
 * Scope: SCUS_976.15, BOOT 0x01EBF7B0, one placement
 */

/* USA boot 0x01EBF7B0, 104 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int sceSifLoadModule(char *path, int arglen, char *args);
extern void func_01EBEC30(char *path);
extern void func_01EBEC68(signed char *path);
extern const char D_01F26190[];   /* ";1" */

int func_01EBF7B0(char *path, int arglen, char *args)
{
    char disc_path[1024];

    strcpy(disc_path, path);
    func_01EBEC30(disc_path + 7);
    func_01EBEC68((signed char *)disc_path);
    strcat(disc_path, D_01F26190);
    return sceSifLoadModule(disc_path, arglen, args);
}
