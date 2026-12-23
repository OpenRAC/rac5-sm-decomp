/* RAC5 role
 * Symbol: func_01EC2708
 * Name: EndCdCallbacks
 * Kind: descriptive
 * Subsystem: CD / Commands
 * Confidence: high
 * Behavior: Ends the callback system of the disc library: hands the function
 *   number -1 to the callback thread if there is one, deletes the four command
 *   semaphores and removes the handler of command 0x80000012 with interrupts
 *   disabled.
 * Evidence: sceCdInit calls it when the library is shut down. The body calls
 *   DeleteSema for four semaphores and sceSifRemoveCmdHandler for the command
 *   that the function at 0x01EC2800 installs.
 * Scope: SCUS_976.15, BOOT 0x01EC2708, one placement
 */

/* USA boot 0x01EC2708, 160 bytes. */
extern int D_01EFC714;
extern int D_01EFC720;
extern int _sceCd_ncmd_semid;
extern int _sceCd_scmd_semid;
extern int _sceCd_rcmd_semid;
extern int sceCdCbfunc_num;
extern int SignalSema(int);
extern int DeleteSema(int);
extern int DIntr(void);
extern int EIntr(void);
extern void sceSifRemoveCmdHandler(unsigned int id);

void func_01EC2708(void)
{
    int interrupts_enabled;

    if (D_01EFC714 != 0) {
        /* A group of its own, as a statement macro leaves it: the store stays in front of the next load. */
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 5 of 40 words differ */
            sceCdCbfunc_num = -1;
        } while (0);
        SignalSema(D_01EFC720);
    }
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(_sceCd_rcmd_semid);
    DeleteSema(D_01EFC720);
    interrupts_enabled = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (interrupts_enabled)
        EIntr();
}
