/* RAC5 role
 * Symbol: func_01EC0FB8
 * Name: LoadStartHostModule
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Loads and starts an I/O processor module from the host device,
 *   stores the result of its start and returns the result of the load.
 * Evidence: hostdrvRegisterDevice stores this address in the module start
 *   slot of the host driver. The body only calls sceSifLoadStartModule with
 *   the same four arguments.
 * Scope: SCUS_976.15, BOOT 0x01EC0FB8, one placement
 */

/* USA boot 0x01EC0FB8, 28 bytes. */
extern int sceSifLoadStartModule(char *path, int arglen, char *args, int *modres);

int func_01EC0FB8(char *path, int arglen, char *args, int *result)
{
    return sceSifLoadStartModule(path, arglen, args, result);
}
