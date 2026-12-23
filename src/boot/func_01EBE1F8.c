/* RAC5 role
 * Symbol: func_01EBE1F8
 * Name: ShutdownHardDisk
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Stops the hard disk device: sends command 0x5003 to the
 *   partition file system, removes the power-off thread and switches the
 *   expansion bay off, each step only when its module is loaded. Returns 0.
 * Evidence: hdddrvRegisterDevice stores this address in the shutdown slot of
 *   the hard disk driver. The body looks for the modules pfs and dev9, calls
 *   func_01EBDBB0 and sends command 0x4402 to the device dev9x. The module
 *   search counts as success for any result but 0.
 * Scope: SCUS_976.15, BOOT 0x01EBE1F8, one placement
 */

/* USA boot 0x01EBE1F8, 132 bytes. */
extern int sceSifSearchModuleByName(const char *name);
extern int sceDevctl(const char *device, int command, const void *argument,
                     unsigned argument_size, void *output, unsigned output_size);
extern void func_01EBDBB0(void);
extern const char D_01F260A0[];   /* "pfs:" */
extern const char D_01F260A8[];   /* "dev9x:" */
extern const char D_01F260E8[];   /* "dev9" */
extern const char D_01F26130[];   /* "pfs" */

int func_01EBE1F8(const char *device)
{
    if (sceSifSearchModuleByName(D_01F26130) != 0)
        sceDevctl(D_01F260A0, 0x5003, 0, 0, 0, 0);
    if (sceSifSearchModuleByName(D_01F260E8) != 0) {
        func_01EBDBB0();
        sceDevctl(D_01F260A8, 0x4402, 0, 0, 0, 0);
    }
    return 0;
}
