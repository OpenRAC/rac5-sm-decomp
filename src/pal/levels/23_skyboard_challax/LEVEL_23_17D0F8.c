/* RAC5 role
 * Symbol: func_17D0F8
 * Name: SaveRacerStartPosition
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: medium
 * Behavior: Waits under a black overlay, saves the current position for one of four
 *   racers and enters the start countdown. A slot outside the four skips the copy.
 * Evidence: After the state 2 delay, three components from func_018F18 go into a 16-byte
 *   slot. The fallback for a missing racer calls func_056D40 conditionally.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x17E4F8
 */
typedef struct V {
    float x, y, z;
    float pad;
} V;
typedef struct T {
    char pad0[0xAD];
    unsigned char bAD;
} T;
typedef struct O {
    char pad0[0x45];
    unsigned char b45;
    char pad46[0x12];
    T *f58;
    char pad5C[0x14];
    float f70;
} O;
extern int func_0B30D0(int a);
extern void func_09CD40(int a, int b, int c, int d, int e, int f);
extern void func_05ADA8(float f);
extern int func_056468(void);
extern void func_056D40(int a);
extern float *func_018F18(void);
extern void func_17CAE0(O *o, int a, int b);

void func_17D0F8(O *o)
{
    T *t;
    float *v;
    float *d;
    float x;
    int i;
    t = o->f58;
    func_0B30D0(0x16);
    func_09CD40(0, 0xFF000000, 0x30, 0x26, 0x1E, 0);
    func_05ADA8(0.0f);
    if (t->bAD >= 4) {
        if (func_056468())
            func_056D40(1);
        return;
    }
    x = o->f70 - 1.0f;
    o->f70 = x;
    if (!(x > 0.0f)) {
        i = t->bAD;
        v = func_018F18();
        d = (float *)(i * 16 + (int)t);
        d[0] = v[0];
        d[1] = v[1];
        d[2] = v[2];
        func_17CAE0(o, o->b45, 3);
    }
}
