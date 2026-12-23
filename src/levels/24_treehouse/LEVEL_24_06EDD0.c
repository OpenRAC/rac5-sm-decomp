/* RAC5 role
 * Symbol: func_06EDD0
 * Name: ReleaseTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Ends the timed damage effect of one slot. It takes the update
 *   function func_06EAC8 out of the callback chain of the object, stops the
 *   sound of the slot and puts the replaced update function back when
 *   func_06EAC8 is still the current one. The last used slot then moves into
 *   the free place, and its voice gets the new address of its holder.
 * Evidence: func_06EAC8 is the update function that runs such an effect, and
 *   LEVEL_01:0x074188 fills the slots of D_00205D20 and counts them in
 *   D_001C6D34. func_073CD0 takes a callback out of the chain of an object and
 *   func_07B218 stops a positional sound.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x06EDD0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x06EDD0 */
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
extern T D_00205D20[];
extern int D_001C6D34;
extern void func_06EAC8(void *object);
extern void func_073CD0(X *x, int f);
extern void func_07B218(Y *y);

void func_06EDD0(T *t)
{
    int n;
    T *last;

    func_073CD0(t->x, (int)func_06EAC8);
    func_07B218(t->y);
    t->y = 0;
    if (t->x->z48->cb == func_06EAC8)
        t->x->z48->cb = t->f4;
    n = --D_001C6D34;
    if (n != 0) {
        last = &D_00205D20[n];
        if (t != last) {
            *t = *last;
            if (t->y != 0)
                t->y->p10 = &t->y;
        }
    }
}
