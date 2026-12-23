/* RAC5 role
 * Symbol: func_01EC0E00
 * Name: InitializeHostDevice
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Initialize operation of the host device. Does nothing and
 *   returns 0.
 * Evidence: hostdrvRegisterDevice stores this address in the initialize slot
 *   of the host driver. The two parameters follow that slot; the body reads
 *   neither.
 * Scope: SCUS_976.15, BOOT 0x01EC0E00, one placement
 */

/* USA boot 0x01EC0E00, 8 bytes. */
int func_01EC0E00(const char *device, int arg)
{
    return 0;
}
