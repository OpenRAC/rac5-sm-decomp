/* RAC5 role
 * Symbol: func_01EC2800
 * Name: InstallCdCommandHandler
 * Kind: descriptive
 * Subsystem: CD / Commands
 * Confidence: high
 * Behavior: Registers the handler for command 0x80000012 with interrupts
 *   disabled, then sets D_01EFC748. Always returns 1.
 * Evidence: sceCdInit calls this body. sceSifAddCmdHandler receives
 *   func_01EC27A8. D_01EFC724 is 1 only during the registration and D_01EFC748
 *   is set at the end.
 * Scope: SCUS_976.15, BOOT 0x01EC2800, one placement
 */

/* USA boot 0x01EC2800, 120 bytes. The interrupt state is restored only when
 * interrupts were enabled.
 */
extern int D_01EFC724;
extern int D_01EFC748;
extern int DIntr(void);
extern int EIntr(void);
extern void func_01EC27A8(void *packet, void *arg);
extern unsigned int sceSifAddCmdHandler(unsigned int id, void *handler, void *data);

int func_01EC2800(void)
{
    int interrupts_enabled;

    D_01EFC724 = 1;
    interrupts_enabled = DIntr();
    sceSifAddCmdHandler(0x80000012u, (void *)func_01EC27A8, 0);
    if (interrupts_enabled)
        EIntr();
    D_01EFC724 = 0;
    D_01EFC748 = 1;
    return 1;
}
