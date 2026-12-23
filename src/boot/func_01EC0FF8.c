/* RAC5 role
 * Symbol: func_01EC0FF8
 * Name: ExecuteHostProgram
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Starts a program from the host device with an argument list.
 *   Returns 0 when the call comes back.
 * Evidence: hostdrvRegisterDevice stores this address in the program start
 *   slot of the host driver. The body only calls LoadExecPS2.
 * Scope: SCUS_976.15, BOOT 0x01EC0FF8, one placement
 */

/* USA boot 0x01EC0FF8, 32 bytes. */
extern void LoadExecPS2(const char *path, int count, const char *const *arguments);

int func_01EC0FF8(const char *path, int argc, char **argv)
{
    LoadExecPS2(path, argc, (const char *const *)argv);
    return 0;
}
