/* RAC5 role
 * Symbol: iSetTimerAlarm
 * Name: iSetTimerAlarm
 * Kind: recovered
 * Subsystem: Kernel library / Timer
 * Confidence: high
 * Behavior: Starts an alarm that calls a function after a time, for use in
 *   interrupt handlers. Takes a free alarm record and a timer, stores the
 *   function and its argument and starts the timer. Returns the alarm number,
 *   0x80000016 without a function, 0x80008005 without a free record or the
 *   error of the timer.
 * Evidence: The boot symbol table names this address. func_01ED9F10 is the
 *   timer function that calls the alarm function. D_01FE99C0 is the list of
 *   free records. It does the same as SetTimerAlarm without disabling
 *   interrupts. The timer number is volatile because func_01ED9F10 clears it
 *   at interrupt time.
 * Scope: SCUS_976.15, BOOT 0x01EDA0A0, one placement
 */

/* USA boot 0x01EDA0A0, 240 bytes. Ported from OpenRAC/rac4-decomp
 * src/core/0012EAA8.c (func_0012EAA8).
 */
typedef struct Type1 {
    struct Type1 *f0;
    volatile int id;
    int x8;
    int xC;
} Type1;

extern Type1 *D_01FE99C0;
extern int iAllocTimerCounter(void);
extern int iSetTimerHandler(int id, unsigned long time, void *function, void *argument);
extern int iStartTimerCounter(int id);
extern unsigned long func_01ED9F10(int timer, unsigned long time, unsigned long now, Type1 *alarm);

static inline Type1 *var1(void) {
    Type1 *n = D_01FE99C0;
    if (n != 0) {
        D_01FE99C0 = n->f0;
    }
    return n;
}

static inline void var2(Type1 *n) {
    n->f0 = D_01FE99C0;
    D_01FE99C0 = n;
}

int iSetTimerAlarm(int a, int b, int c) {
    Type1 *n;
    int id;

    if (b == 0) {
        return 0x80000016;
    }
    n = var1();
    if (n == 0) {
        return 0x80008005;
    }
    id = iAllocTimerCounter();
    if (id < 0) {
        var2(n);
        n->id = 0;
        return id;
    }
    n->x8 = b;
    n->xC = c;
    n->id = id;
    iSetTimerHandler(id, a, func_01ED9F10, n);
    iStartTimerCounter(id);
    return ((int)n << 4) | (id & 0xFE) | 1;
}
