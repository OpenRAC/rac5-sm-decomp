/* RAC5 role
 * Symbol: func_05D408
 * Name: ReleaseTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Ends the timed damage effect of one slot. It takes the update
 *   function func_05D100 out of the callback chain of the object, stops the
 *   sound of the slot and puts the replaced update function back when
 *   func_05D100 is still the current one. The last used slot then moves into
 *   the free place, and its voice gets the new address of its holder.
 * Evidence: func_05D100 is the update function that runs such an effect, and
 *   LEVEL_01:0x074188 fills the slots of D_00181E88 and counts them in
 *   D_0014AD34. func_05E610 takes a callback out of the chain of an object and
 *   func_0655E8 stops a positional sound.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x05D408; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x05D408 */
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
extern T D_00181E88[];
extern int D_0014AD34;
extern void func_05D100(void *object);
extern void func_05E610(X *x, int f);
extern void func_0655E8(Y *y);

void func_05D408(T *t)
{
    int n;
    T *last;

    func_05E610(t->x, (int)func_05D100);
    func_0655E8(t->y);
    t->y = 0;
    if (t->x->z48->cb == func_05D100)
        t->x->z48->cb = t->f4;
    n = --D_0014AD34;
    if (n != 0) {
        last = &D_00181E88[n];
        if (t != last) {
            *t = *last;
            if (t->y != 0)
                t->y->p10 = &t->y;
        }
    }
}
