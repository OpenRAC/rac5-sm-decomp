/* RAC5 role
 * Symbol: func_01EC0190
 * Name: ShutdownCardDevice
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Stops the memory card device when it is running: closes the card
 *   library, then stops and unloads the modules mcserv and mcman if they are
 *   loaded and clears the running mark D_01EFC6C0. Returns 0 or the first
 *   negative error.
 * Evidence: mcdrvRegisterDevices stores this address in the shutdown slot of
 *   the memory card driver. The body calls sceMcEnd, sceSifSearchModuleByName,
 *   sceSifStopModule and sceSifUnloadModule.
 * Scope: SCUS_976.15, BOOT 0x01EC0190, one placement
 */

/* USA boot 0x01EC0190, 196 bytes. */
extern int D_01EFC6C0;            /* the card modules are running */
extern int sceMcEnd(void);
extern int sceSifSearchModuleByName(const char *name);
extern int sceSifStopModule(int id, int arglen, char *args, int *result);
extern int sceSifUnloadModule(int id);
extern const char D_01F261F8[];   /* "mcman" */
extern const char D_01F26210[];   /* "mcserv" */

int func_01EC0190(const char *device)
{
    int module_result;
    int module;
    int result;

    if (D_01EFC6C0 != 0) {
        sceMcEnd();
        module = sceSifSearchModuleByName(D_01F26210);
        if (module >= 0) {
            result = sceSifStopModule(module, 0, 0, &module_result);
            if (result < 0)
                return result;
            result = sceSifUnloadModule(module);
            if (result < 0)
                return result;
        }
        module = sceSifSearchModuleByName(D_01F261F8);
        if (module >= 0) {
            result = sceSifStopModule(module, 0, 0, &module_result);
            if (result < 0)
                return result;
            result = sceSifUnloadModule(module);
            if (result < 0)
                return result;
        }
        D_01EFC6C0 = 0;
    }
    return 0;
}
