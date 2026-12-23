/* RAC5 role
 * Symbol: SetTimerHandler
 * Name: SetTimerHandler
 * Kind: recovered
 * Subsystem: Kernel library / Timers
 * Confidence: high
 * Behavior: Gives a timer a function that runs after a time. It calls
 *   iSetTimerHandler with interrupts disabled and enables them again if they
 *   were enabled before. Returns the result of that function.
 * Evidence: The boot symbol table names this address and iSetTimerHandler.
 *   DIntr returns whether interrupts were enabled.
 * Scope: SCUS_976.15, BOOT 0x01ED9DC0, one placement
 */

/* USA boot 0x01ED9DC0, 124 bytes. */
typedef unsigned long TimerTick;
typedef TimerTick (*TimerFunction)(int timer, TimerTick time, TimerTick now, void *argument);

extern int DIntr(void);
extern int EIntr(void);
extern int iSetTimerHandler(int id, TimerTick time, TimerFunction function, void *argument);

int SetTimerHandler(int id, TimerTick time, TimerFunction function, void *argument) {
    int was;
    int r;

    was = DIntr();
    r = iSetTimerHandler(id, time, function, argument);
    if (was != 0) EIntr();
    return r;
}
