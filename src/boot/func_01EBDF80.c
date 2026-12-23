/* RAC5 role
 * Symbol: func_01EBDF80
 * Name: InitializeHardDisk
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Starts the hard disk device: loads dev9, atad, hdd and pfs from
 *   a module directory when they are not present, each with its start options
 *   and repeated until the load succeeds, and starts the power-off thread.
 *   Returns 0, and stops early with 0 when the start result of dev9 or hdd is
 *   1.
 * Evidence: hdddrvRegisterDevice stores this address in the initialize slot
 *   of the hard disk driver. The body calls ps2fioLoadStartModule for each
 *   module, func_01EBDB10 after dev9 and func_01EBDC90 and func_01EBDD80 for
 *   the options.
 * Scope: SCUS_976.15, BOOT 0x01EBDF80, one placement
 */

/* USA boot 0x01EBDF80, 632 bytes. */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int sceSifSearchModuleByName(const char *name);
extern int ps2fioLoadStartModule(const char *path, int arglen, const char *args, int *result);
extern void func_01EBDB10(void);
extern int func_01EBDC90(char *arguments, int option_o, int option_n);
extern int func_01EBDD80(char *arguments, int option_m, int option_o, int option_n);
extern const char D_01F260E8[];   /* "dev9" */
extern const char D_01F260F0[];   /* "/" */
extern const char D_01F260F8[];   /* "dev9.irx" */
extern const char D_01F26108[];   /* "atad" */
extern const char D_01F26110[];   /* "atad.irx" */
extern const char D_01F26120[];   /* "hdd" */
extern const char D_01F26128[];   /* "hdd.irx" */
extern const char D_01F26130[];   /* "pfs" */
extern const char D_01F26138[];   /* "pfs.irx" */

int func_01EBDF80(const char *device, const char *module_dir)
{
    char path[1024];
    char hdd_arguments[32];
    char pfs_arguments[32];
    int result;
    int arglen;

    if (sceSifSearchModuleByName(D_01F260E8) < 0) {
        strcpy(path, module_dir);
        if (module_dir[strlen(module_dir) - 1] != '/')
            strcat(path, D_01F260F0);
        strcat(path, D_01F260F8);
        while (ps2fioLoadStartModule(path, 0, 0, &result) < 0)
            ;
        if (result == 1)
            return 0;
        func_01EBDB10();
    }
    if (sceSifSearchModuleByName(D_01F26108) < 0) {
        strcpy(path, module_dir);
        if (module_dir[strlen(module_dir) - 1] != '/')
            strcat(path, D_01F260F0);
        strcat(path, D_01F26110);
        while (ps2fioLoadStartModule(path, 0, 0, &result) < 0)
            ;
    }
    if (sceSifSearchModuleByName(D_01F26120) < 0) {
        arglen = func_01EBDC90(hdd_arguments, 5, 20);
        strcpy(path, module_dir);
        if (module_dir[strlen(module_dir) - 1] != '/')
            strcat(path, D_01F260F0);
        strcat(path, D_01F26128);
        while (ps2fioLoadStartModule(path, arglen, hdd_arguments, &result) < 0)
            ;
        if (result == 1)
            return 0;
    }
    if (sceSifSearchModuleByName(D_01F26130) < 0) {
        arglen = func_01EBDD80(pfs_arguments, 4, 10, 40);
        strcpy(path, module_dir);
        if (module_dir[strlen(module_dir) - 1] != '/')
            strcat(path, D_01F260F0);
        strcat(path, D_01F26138);
        while (ps2fioLoadStartModule(path, arglen, pfs_arguments, &result) < 0)
            ;
    }
    return 0;
}
