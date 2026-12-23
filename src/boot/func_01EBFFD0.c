/* RAC5 role
 * Symbol: func_01EBFFD0
 * Name: InitializeCardDevice
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Starts the memory card device once: loads the modules sio2man,
 *   mcman and mcserv from a directory when they are not present, repeating
 *   each load until it succeeds, starts the card library and sets the running
 *   mark D_01EFC6C0. Returns 0.
 * Evidence: mcdrvRegisterDevices stores this address in the initialize slot
 *   of the memory card driver. The body calls sceSifSearchModuleByName,
 *   ps2fioLoadModule and sceMcInit.
 * Scope: SCUS_976.15, BOOT 0x01EBFFD0, one placement
 */

/* USA boot 0x01EBFFD0, 448 bytes. */
extern int D_01EFC6C0;            /* the card modules are running */
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int sceSifSearchModuleByName(const char *name);
extern int ps2fioLoadModule(const char *path, int arglen, const char *args);
extern int sceMcInit(void);
extern const char D_01F261B8[];   /* "/" */
extern const char D_01F261E0[];   /* "sio2man" */
extern const char D_01F261E8[];   /* "sio2man.irx" */
extern const char D_01F261F8[];   /* "mcman" */
extern const char D_01F26200[];   /* "mcman.irx" */
extern const char D_01F26210[];   /* "mcserv" */
extern const char D_01F26218[];   /* "mcserv.irx" */

int func_01EBFFD0(const char *device, const char *module_path)
{
    char path[1024];

    if (D_01EFC6C0 == 1)
        return 0;
    if (sceSifSearchModuleByName(D_01F261E0) < 0) {
        strcpy(path, module_path);
        if (module_path[strlen(module_path) - 1] != '/')
            strcat(path, D_01F261B8);
        strcat(path, D_01F261E8);
        while (ps2fioLoadModule(path, 0, 0) < 0)
            ;
    }
    if (sceSifSearchModuleByName(D_01F261F8) < 0) {
        strcpy(path, module_path);
        if (module_path[strlen(module_path) - 1] != '/')
            strcat(path, D_01F261B8);
        strcat(path, D_01F26200);
        while (ps2fioLoadModule(path, 0, 0) < 0)
            ;
    }
    if (sceSifSearchModuleByName(D_01F26210) < 0) {
        strcpy(path, module_path);
        if (module_path[strlen(module_path) - 1] != '/')
            strcat(path, D_01F261B8);
        strcat(path, D_01F26218);
        while (ps2fioLoadModule(path, 0, 0) < 0)
            ;
    }
    sceMcInit();
    D_01EFC6C0 = 1;
    return 0;
}
