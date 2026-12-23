/* RAC5 role
 * Symbol: InitTimer
 * Name: InitTimer
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Prepares the 128 timer counters on a free list, sets up the
 *   alarm records and installs the interrupt handler of hardware timer 2. Then
 *   programs the timer with the given clock selection unless it already
 *   counts, and enables its interrupt. Returns 0, or a negative code when the
 *   timer is already initialised or the handler cannot be installed.
 * Evidence: The boot symbol table names this address, and _InitSys calls it
 *   with 2. SetT2_COUNT, SetT2_COMP and SetT2_MODE write the timer registers,
 *   and AddIntcHandler2 receives cause 11, the interrupt of timer 2.
 *   iAllocTimerCounter takes counters from the same free list.
 * Scope: SCUS_976.15, BOOT 0x01ED92E0, one placement
 */

/* USA boot 0x01ED92E0, 340 bytes. */
typedef unsigned long TimerTick;

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;
    unsigned int flags;
    TimerTick start;
    TimerTick elapsed;
    TimerTick alarm_ticks;
    int handler_words[6];
} TimerCounter;

typedef struct {
    TimerTick overflows;
    int interrupt_id;
    int serial;
    int used;
    TimerCounter *free_list;
    TimerCounter *head;
    int active;
} TimerState;

extern TimerState D_01EFFF90;
extern TimerCounter D_01FE75C0[128];
extern void *memset(void *buffer, int value, unsigned int size);
extern int _InitAlarm(void);
extern int func_01ED9728(int cause, void *argument, void *address);
extern int AddIntcHandler2(int cause, int (*handler)(int, void *, void *), int next, void *argument);
extern int DIntr(void);
extern int EIntr(void);
extern void SetT2_COUNT(unsigned int value);
extern void SetT2_COMP(unsigned int value);
extern void SetT2_MODE(unsigned int value);
extern int EnableIntc(int cause);

int InitTimer(int clock)
{
    int i;
    int id;
    int enabled;
    unsigned int mode;

    if (D_01EFFF90.interrupt_id >= 0)
        return 0x80008001;

    D_01EFFF90.overflows = 0;
    D_01EFFF90.used = 0;
    memset(D_01FE75C0, 0, sizeof(D_01FE75C0));
    D_01EFFF90.free_list = D_01FE75C0;
    for (i = 127; i >= 0; i--)
        D_01FE75C0[i].next = &D_01FE75C0[i + 1];
    D_01FE75C0[127].next = 0;
    _InitAlarm();

    id = AddIntcHandler2(11, func_01ED9728, 0, 0);
    if (id < 0)
        return 0x80009021;
    D_01EFFF90.interrupt_id = id;

    enabled = DIntr();
    mode = *(volatile unsigned int *)0x10001010;
    mode = (mode & ~3u) | clock;
    mode |= 0x300;
    if (!(mode & 0x80)) {
        mode |= 0xC80;
        SetT2_COUNT(0);
        SetT2_COMP(0xFFFF);
    }
    SetT2_MODE(mode);
    EnableIntc(11);
    if (enabled)
        EIntr();
    return 0;
}
