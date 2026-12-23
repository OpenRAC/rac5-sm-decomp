/* RAC5 role
 * Symbol: func_01EC0F98
 * Name: LoadHostModule
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Loads an I/O processor module from the host device with an
 *   argument block and returns the result.
 * Evidence: hostdrvRegisterDevice stores this address in the module loading
 *   slot of the host driver. The body only calls sceSifLoadModule.
 * Scope: SCUS_976.15, BOOT 0x01EC0F98, one placement
 */

/* USA boot 0x01EC0F98, 28 bytes. */
extern int sceSifLoadModule(char *path, int arglen, char *args);

int func_01EC0F98(char *path, int arglen, char *args)
{
    return sceSifLoadModule(path, arglen, args);
}
