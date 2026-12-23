/* RAC5 role
 * Symbol: SetTimerAlarm
 * Name: SetTimerAlarm
 * Kind: recovered
 * Subsystem: Kernel library / Timer
 * Confidence: high
 * Behavior: Starts an alarm that calls a function after a time. Takes a free
 *   alarm record and a timer, stores the function and its argument and starts
 *   the timer. Returns the alarm number, 0x80000016 without a function,
 *   0x80008005 without a free record or the error of the timer.
 * Evidence: The boot symbol table names this address. func_01ED9F10 is the
 *   timer function that calls the alarm function. D_01FE99C0 is the list of
 *   free records. The timer number is volatile because func_01ED9F10 clears it
 *   at interrupt time.
 * Scope: SCUS_976.15, BOOT 0x01ED9F70, one placement
 */

/* USA boot 0x01ED9F70, 300 bytes. Ported from OpenRAC/rac4-decomp
 * src/core/0012E978.c (func_0012E978).
 */
typedef struct Type1 {
    struct Type1 *f0;
    volatile int id;
    void *f8;
    void *arg;
} Type1;
extern Type1 *D_01FE99C0;
extern int AllocTimerCounter(void);
extern int SetTimerHandler(int id, unsigned long time, void *cb, void *arg);
extern int StartTimerCounter(int id);
extern unsigned long func_01ED9F10(int timer, unsigned long time, unsigned long now, Type1 *alarm);
extern int DIntr(void);
extern int EIntr(void);

int SetTimerAlarm(int arg0, void *f8, void *arg)
{
    Type1 *p;
    Type1 *q;
    int di;
    int id;

    if (f8 == 0) {
        return 0x80000016;
    }
    di = DIntr();
    q = D_01FE99C0;
    if (q) {
        D_01FE99C0 = q->f0;
    }
    p = q;
    if (p == 0) {
        if (di) {
            EIntr();
        }
        return 0x80008005;
    }
    id = AllocTimerCounter();
    if (id < 0) {
        p->f0 = D_01FE99C0;
        D_01FE99C0 = p;
        p->id = 0;
        if (di) {
            EIntr();
        }
        return id;
    }
    p->f8 = f8;
    p->arg = arg;
    p->id = id;
    SetTimerHandler(id, arg0, func_01ED9F10, p);
    StartTimerCounter(id);
    if (di) {
        EIntr();
    }
    return ((unsigned int)p << 4) | (id & 0xFE) | 1;
}
