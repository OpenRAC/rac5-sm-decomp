/* RAC5 role
 * Symbol: func_065ED8
 * Name: ReleaseTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Ends the timed damage effect of one slot. It takes the update
 *   function func_065B80 out of the callback chain of the object, stops the
 *   sound of the slot and puts the replaced update function back when
 *   func_065B80 is still the current one. The last used slot then moves into
 *   the free place, and its voice gets the new address of its holder.
 * Evidence: func_065B80 is the update function that runs such an effect, and
 *   LEVEL_01:0x074188 fills the slots of D_001EC670 and counts them in
 *   D_001A4C84. func_06A5C8 takes a callback out of the chain of an object and
 *   func_0737C8 stops a positional sound.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x065ED8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x065ED8 */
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
extern T D_001EC670[];
extern int D_001A4C84;
extern void func_065B80(void *object);
extern void func_06A5C8(X *x, int f);
extern void func_0737C8(Y *y);

void func_065ED8(T *t)
{
    int n;
    T *last;

    func_06A5C8(t->x, (int)func_065B80);
    func_0737C8(t->y);
    t->y = 0;
    if (t->x->z48->cb == func_065B80)
        t->x->z48->cb = t->f4;
    n = --D_001A4C84;
    if (n != 0) {
        last = &D_001EC670[n];
        if (t != last) {
            *t = *last;
            if (t->y != 0)
                t->y->p10 = &t->y;
        }
    }
}
