/* RAC5 role
 * Symbol: func_01EC0E08
 * Name: ShutdownHostDevice
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Shutdown operation of the host device. Does nothing and returns
 *   0.
 * Evidence: hostdrvRegisterDevice stores this address in the shutdown slot
 *   of the host driver. The body does not read its parameter.
 * Scope: SCUS_976.15, BOOT 0x01EC0E08, one placement
 */

/* USA boot 0x01EC0E08, 8 bytes. */
int func_01EC0E08(const char *device)
{
    return 0;
}
