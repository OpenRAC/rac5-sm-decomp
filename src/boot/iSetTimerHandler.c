/* RAC5 role
 * Symbol: iSetTimerHandler
 * Name: iSetTimerHandler
 * Kind: recovered
 * Subsystem: Kernel library / Timers
 * Confidence: high
 * Behavior: Gives a timer a function that runs after a time, with an
 *   argument and the global pointer of the caller, for use in interrupt
 *   handlers. Without a function it removes the old one. Returns 0, 0x80008002
 *   for a wrong timer number or 0x80000010 when the function of this timer is
 *   running.
 * Evidence: The boot symbol table names this address, and SetTimerHandler
 *   calls it with interrupts disabled. func_01ED96F0 takes the timer out of
 *   the waiting list, func_01ED9668 enters it again and func_01ED94D8 sets the
 *   hardware timer.
 * Scope: SCUS_976.15, BOOT 0x01ED9CB0, one placement
 */

/* USA boot 0x01ED9CB0, 268 bytes. The timer record lies at the upper bits of
 * the timer number.
 */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

typedef unsigned long TimerTick;
typedef TimerTick (*TimerFunction)(int timer, TimerTick time, TimerTick now, void *argument);

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;                /* 0x08 */
    unsigned int flags;             /* 0x0C: 1 = runs, 2 = has a function */
    TimerTick start;                /* 0x10 */
    TimerTick elapsed;              /* 0x18 */
    TimerTick alarm_ticks;          /* 0x20 */
    TimerFunction function;         /* 0x28 */
    void *gp;                       /* 0x2C */
    void *argument;                 /* 0x30 */
} TimerCounter;

typedef struct {
    unsigned char reserved_00[0x18];
    TimerCounter *head;             /* 0x18 */
    int current;                    /* 0x1C: number of the timer whose function runs */
    TimerCounter *next;             /* 0x20: the timer that is looked at after it */
} TimerState;

extern TimerState D_01EFFF90;

extern TimerCounter *func_01ED96F0(TimerCounter *timer);
extern void func_01ED9668(TimerCounter *timer);
extern void func_01ED94D8(TimerTick now);
extern TimerTick iGetTimerSystemTime(void);

int iSetTimerHandler(int id, TimerTick time, TimerFunction function, void *argument)
{
    TimerCounter *timer = (TimerCounter *)(((unsigned int)id >> 10) << 6);
    TimerState *state;
    TimerCounter *next;

    if (id < 0 || (id & 0x3FF) != timer->id)
        return 0x80008002;
    state = &D_01EFFF90;
    if (state->current == id)
        return 0x80000010;
    if (timer->flags & 2) {
        next = func_01ED96F0(timer);
        if (state->next == timer)
            state->next = next;
    }
    timer->function = function;
    if (function == 0) {
        timer->flags &= ~2;
    } else {
        timer->alarm_ticks = time;
        timer->flags |= 2;
        CpuStoreGp(&timer->gp);
        timer->argument = argument;
        if (timer->flags & 1)
            func_01ED9668(timer);
    }
    func_01ED94D8(iGetTimerSystemTime());
    return 0;
}
