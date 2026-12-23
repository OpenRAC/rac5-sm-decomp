/* RAC5 role
 * Symbol: func_07BEC8
 * Name: ReleaseTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Ends the timed damage effect of one slot. It takes the update
 *   function func_07BBC0 out of the callback chain of the object, stops the
 *   sound of the slot and puts the replaced update function back when
 *   func_07BBC0 is still the current one. The last used slot then moves into
 *   the free place, and its voice gets the new address of its holder.
 * Evidence: func_07BBC0 is the update function that runs such an effect, and
 *   LEVEL_01:0x074188 fills the slots of D_002890B0 and counts them in
 *   D_0023EF74. func_080DF0 takes a callback out of the chain of an object and
 *   func_088AA8 stops a positional sound.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x07BEC8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x07BEC8 */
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
extern T D_002890B0[];
extern int D_0023EF74;
extern void func_07BBC0(void *object);
extern void func_080DF0(X *x, int f);
extern void func_088AA8(Y *y);

void func_07BEC8(T *t)
{
    int n;
    T *last;

    func_080DF0(t->x, (int)func_07BBC0);
    func_088AA8(t->y);
    t->y = 0;
    if (t->x->z48->cb == func_07BBC0)
        t->x->z48->cb = t->f4;
    n = --D_0023EF74;
    if (n != 0) {
        last = &D_002890B0[n];
        if (t != last) {
            *t = *last;
            if (t->y != 0)
                t->y->p10 = &t->y;
        }
    }
}
