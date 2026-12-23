/* RAC5 role
 * Symbol: func_01EBF8D8
 * Name: ExecuteDiscProgram
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Turns a path into the disc form, upper case with backslashes and
 *   the suffix ;1, and starts that program with an argument list. Returns 0
 *   when the call comes back.
 * Evidence: cdvddrvRegisterDevice stores this address in the program start
 *   slot of the disc driver. The body calls LoadExecPS2. func_01EBEC30 and
 *   func_01EBEC68 convert the copy to upper case and backslashes and
 *   D_01F26190 is the version suffix ;1.
 * Scope: SCUS_976.15, BOOT 0x01EBF8D8, one placement
 */

/* USA boot 0x01EBF8D8, 108 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern void LoadExecPS2(const char *path, int count, const char *const *arguments);
extern void func_01EBEC30(char *path);
extern void func_01EBEC68(signed char *path);
extern const char D_01F26190[];   /* ";1" */

int func_01EBF8D8(const char *path, int argc, char **argv)
{
    char disc_path[1024];

    strcpy(disc_path, path);
    func_01EBEC30(disc_path + 7);
    func_01EBEC68((signed char *)disc_path);
    strcat(disc_path, D_01F26190);
    LoadExecPS2(disc_path, argc, (const char *const *)argv);
    return 0;
}
