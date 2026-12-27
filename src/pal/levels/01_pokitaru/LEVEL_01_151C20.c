/* RAC5 role
 * Symbol: func_151C20
 * Name: InitThrownEffect
 * Kind: descriptive
 * Subsystem: Effects / Spawning
 * Confidence: high
 * Behavior: Clears the leading halfword, sets up the embedded effect with the supplied
 *   vectors and two float arguments, and sets its final parameter to 50.
 * Evidence: func_153FC0 and func_154248 use this for four-point and thrown effects.
 *   func_02E5D8 receives D_00391DDC and D_00391B38. The units of 50 are unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x152F48
 */
/* LEVEL_02.REL:0x158498 -- clears the first halfword of the object, mounts the
   two fixed sub-tables at 0x48 and sets the 60-second delay at 0x80. */
typedef struct {
    short w_00;
    char pad0[0x46];
    char f_48[1];
    char pad1[0x80 - 0x49];
    float f_80;
} Obj;

extern char D_00391DDC[];
extern char D_00391B38[];

void func_02E5D8(void *a0, void *a1, void *a2, void *a3, void *t0, float f1, float f2);

void func_151C20(Obj *a0, void *a1, void *a2, float f1, float f2)
{
    a0->w_00 = 0;
    func_02E5D8(a0->f_48, D_00391DDC, D_00391B38, a1, a2, f1, f2);
    a0->f_80 = 50.0f;
}
