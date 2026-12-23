/* RAC5 role
 * Symbol: func_01EBEEF8
 * Name: ShutdownDiscDevice
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Shutdown operation of the disc device. Does nothing and returns
 *   0.
 * Evidence: cdvddrvRegisterDevice stores this address in the shutdown slot
 *   of the disc driver. ps2fioShutdownDevice calls that slot with the device
 *   path.
 * Scope: SCUS_976.15, BOOT 0x01EBEEF8, one placement
 */

/* USA boot 0x01EBEEF8, 8 bytes. */
int func_01EBEEF8(const char *device)
{
    return 0;
}
