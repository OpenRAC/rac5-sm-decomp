/* RAC5 role
 * Symbol: func_01ED94D8
 * Name: ScheduleNextTimer
 * Kind: descriptive
 * Subsystem: Kernel library / Timer
 * Confidence: high
 * Behavior: Sets the compare register of hardware timer 2 for the next timer
 *   that ends. Does nothing while a timer function runs. Without a waiting
 *   timer it sets the register to 0. Timers that end within 0x7333 ticks of
 *   each other are taken together, and a time that is too close is moved to
 *   0x7333 ticks from now.
 * Evidence: StartTimerSystemTime calls this body with the current time. The
 *   list at D_01EFFF90 is the one that the body at 0x01ED9668 keeps in order
 *   of time, and SetT2_COMP and SetT2_MODE write the registers.
 * Scope: SCUS_976.15, BOOT 0x01ED94D8, one placement
 */

/* USA boot 0x01ED94D8, 400 bytes. */
typedef unsigned long TimerTick;

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;
    unsigned int flags;
    TimerTick start;                /* 0x10 */
    TimerTick elapsed;              /* 0x18 */
    TimerTick alarm_ticks;          /* 0x20 */
} TimerCounter;

typedef struct {
    unsigned char reserved_00[0x18];
    TimerCounter *head;             /* 0x18 */
    int current;                    /* 0x1C */
} TimerState;

#define T2_COUNT (*(volatile unsigned int *)0x10001000)
#define T2_MODE (*(volatile unsigned int *)0x10001010)
#define MARGIN 0x7333

extern TimerState D_01EFFF90;
extern void SetT2_MODE(unsigned int value);
extern void SetT2_COMP(unsigned int value);

void func_01ED94D8(TimerTick now)
{
    TimerCounter *timer = D_01EFFF90.head;
    TimerTick expiry;
    TimerTick other;
    unsigned int mode;
    int shift;

    if (D_01EFFF90.current >= 0)
        return;
    mode = T2_MODE;
    if (timer == 0) {
        SetT2_COMP(0);
        SetT2_MODE(mode & ~0x800);
        return;
    }
    expiry = timer->alarm_ticks + timer->start - timer->elapsed;
    for (timer = timer->next; timer != 0; timer = timer->next) {
        other = timer->alarm_ticks + timer->start - timer->elapsed;
        if (other < expiry + MARGIN)
            expiry = other;
        else
            break;
    }
    shift = mode & 3;
    if ((long)(expiry - now) < MARGIN) {
        SetT2_COMP(T2_COUNT + (int)((TimerTick)MARGIN >> (shift * 4)));
        SetT2_MODE(mode & ~0x800);
        return;
    }
    SetT2_MODE(mode & ~0x800);
    SetT2_COMP((int)(expiry >> (shift * 4)));
}
