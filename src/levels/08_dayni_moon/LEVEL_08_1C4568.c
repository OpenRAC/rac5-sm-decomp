/* RAC5 role
 * Symbol: func_1C4568
 * Name: ResetMootatorAim
 * Kind: descriptive
 * Subsystem: Weapons / Mootator
 * Confidence: medium
 * Behavior: Puts the Mootator back to its idle state: clears its charge, its
 *   state and its target, starts animation 0 with a short blend, stops the
 *   running sound and frees the two target markers when they exist. The state
 *   and the aiming flag in the last two arguments are not read.
 * Evidence: func_084C98 starts an animation of an object, func_088AA8 stops
 *   the sound of a record and func_1199B8 releases an effect. The update
 *   function of the Mootator calls this function with its old state and an
 *   aiming flag when the fire button is released or no target is left.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C4568; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1C4568 */
typedef struct {
    char pad_00[0x04];
    int f_04;
    char pad_08[0x04];
    float f_0C;
    char pad_10[0x3D];
    unsigned char f_4D;
    char pad_4E[0x13A];
    void *f_188;
    char pad_18C[0xF44];
} Sub;

typedef struct {
    char pad_00[0x45];
    unsigned char f_45;
    char pad_46[0x12];
    Sub *f_58;
} Obj;

extern void func_084C98(Obj *o, int a, int b, int c, float f, float g);
extern void func_088AA8(void *p);
extern void func_1199B8(void *p);

void func_1C4568(Obj *a0, int state, int aiming)
{
    Sub *s = a0->f_58;

    s->f_0C = 0.0f;
    a0->f_45 = 0;
    s->f_04 = 0;
    func_084C98(a0, 0, 0, 1, 0.1f, 0.0f);
    if (s->f_188 != 0)
        func_088AA8(s->f_188);
    if (s->f_4D != 0) {
        func_1199B8((char *)s + 0xD0);
        func_1199B8((char *)s + 0x12C);
        s->f_4D = 0;
    }
}
