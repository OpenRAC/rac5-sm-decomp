/* RAC5 role
 * Symbol: _InitSys
 * Name: _InitSys
 * Kind: recovered
 * Subsystem: Kernel library / Setup
 * Confidence: high
 * Behavior: Prepares the kernel services of the program: the system call
 *   table, alarms, hardware timer 2 with the system clock, threads, program
 *   execution, the address translation and the reboot notice of the I/O
 *   processor.
 * Evidence: The boot symbol table names this address. Each step is a call to
 *   a function that the same table names. No result is used.
 * Scope: SCUS_976.15, BOOT 0x01ED8D40, one placement
 */

/* USA boot 0x01ED8D40, 84 bytes. */
extern void supplement_crt0(void);
extern void func_01ED8C30(void);
extern void InitAlarm(void);
extern int InitTimer(int clock);
extern int StartTimerSystemTime(void);
extern int InitThread(void);
extern void InitExecPS2(void);
extern void InitTLBFunctions(void);
extern void sceSifInitRebootNotify(void);

void _InitSys(void)
{
    supplement_crt0();
    func_01ED8C30();
    InitAlarm();
    InitTimer(2);
    StartTimerSystemTime();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
    sceSifInitRebootNotify();
}
