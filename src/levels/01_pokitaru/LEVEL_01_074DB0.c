/* RAC5 role
 * Symbol: func_074DB0
 * Name: ReleaseTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Ends the timed damage effect of one slot. It takes the update
 *   function func_074AA8 out of the callback chain of the object, stops the
 *   sound of the slot and puts the replaced update function back when
 *   func_074AA8 is still the current one. The last used slot then moves into
 *   the free place, and its voice gets the new address of its holder.
 * Evidence: func_074AA8 is the update function that runs such an effect, and
 *   LEVEL_01:0x074188 fills the slots of D_00239E20 and counts them in
 *   D_001F60B4. func_079568 takes a callback out of the chain of an object and
 *   func_080B38 stops a positional sound.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x074DB0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x074DB0 */
typedef struct Y {
    char pad0[0x10];
    void *p10;
} Y;
typedef struct {
    char pad0[0xDC];
    void *cb;
} Z;
typedef struct {
    char pad0[0x48];
    Z *z48;
} X;
typedef struct T {
    X *x;
    void *f4;
    char pad8[0x18];
    Y *y;
} T;
extern T D_00239E20[];
extern int D_001F60B4;
extern void func_074AA8(void *object);
extern void func_079568(X *x, int f);
extern void func_080B38(Y *y);

void func_074DB0(T *t)
{
    int n;
    T *last;

    func_079568(t->x, (int)func_074AA8);
    func_080B38(t->y);
    t->y = 0;
    if (t->x->z48->cb == func_074AA8)
        t->x->z48->cb = t->f4;
    n = --D_001F60B4;
    if (n != 0) {
        last = &D_00239E20[n];
        if (t != last) {
            *t = *last;
            if (t->y != 0)
                t->y->p10 = &t->y;
        }
    }
}
