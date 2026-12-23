/* RAC5 role
 * Symbol: func_06A640
 * Name: ReleaseTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Ends the timed damage effect of one slot. It takes the update
 *   function func_06A338 out of the callback chain of the object, stops the
 *   sound of the slot and puts the replaced update function back when
 *   func_06A338 is still the current one. The last used slot then moves into
 *   the free place, and its voice gets the new address of its holder.
 * Evidence: func_06A338 is the update function that runs such an effect, and
 *   LEVEL_01:0x074188 fills the slots of D_0018BA20 and counts them in
 *   D_00155434. func_06BF28 takes a callback out of the chain of an object and
 *   func_073510 stops a positional sound.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x06A640; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x06A640 */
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
extern T D_0018BA20[];
extern int D_00155434;
extern void func_06A338(void *object);
extern void func_06BF28(X *x, int f);
extern void func_073510(Y *y);

void func_06A640(T *t)
{
    int n;
    T *last;

    func_06BF28(t->x, (int)func_06A338);
    func_073510(t->y);
    t->y = 0;
    if (t->x->z48->cb == func_06A338)
        t->x->z48->cb = t->f4;
    n = --D_00155434;
    if (n != 0) {
        last = &D_0018BA20[n];
        if (t != last) {
            *t = *last;
            if (t->y != 0)
                t->y->p10 = &t->y;
        }
    }
}
