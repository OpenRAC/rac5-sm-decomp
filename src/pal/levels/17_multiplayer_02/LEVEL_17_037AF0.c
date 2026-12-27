/* RAC5 role
 * Symbol: func_037AF0
 * Name: UpdatePlayerMeters
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Adds 0.33 of the maximum to one meter and subtracts 50 from another, clamping
 *   at the maximum and zero respectively.
 * Evidence: In mode 16 a zero result from func_112590 lets func_11C158 record the second
 *   value for the player with flag 25. The second meter's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x037BE0
 */
typedef struct {
    char pad000[0xF4];
    int wF4;
    char pad0F8[0x96C - 0xF8];
    float f96C;
    float f970;
    char pad974[0xB28 - 0x974];
    float fB28;
    float fB2C;
} Obj;

extern int D_001C3920;
extern int func_112590(void);
extern void func_11C158(int a, int b, int c, float f0, float f1);

void func_037AF0(Obj *o)
{
    float a;
    float b;
    float z;
    float *p;
    float *q;
    float *pb;
    float *pz;

    a = o->f96C + o->f970 * 0.33000001311302185f;
    p = (a < o->f970) ? &a : &o->f970;
    o->f96C = *p;
    b = o->fB28 - 50.0f;
    z = 0.0f;
    pb = &b;
    pz = &z;
    q = (z < b) ? pb : pz;
    o->fB28 = *q;
    if (D_001C3920 == 0x10) {
        if (func_112590() == 0) {
            func_11C158(o->wF4 - 1, 1, 0x19, o->fB2C, o->fB28);
        }
    }
}
