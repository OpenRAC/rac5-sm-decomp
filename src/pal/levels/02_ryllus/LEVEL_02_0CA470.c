/* RAC5 role
 * Symbol: func_0CA470
 * Name: DrawMarkedSelection
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list under heading 0x16FA and restarts the description when the
 *   selection changes. Shows a fading marker for flagged entries.
 * Evidence: func_0C0D18 returns the selection and func_13A508 draws marker zero in
 *   rectangle 0x206. The flag's meaning is unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CB1D0
 */
typedef struct {
    short x;
    short p0;
    short p1;
    short p2;
    unsigned short u4;
    unsigned short p3;
    unsigned short u6;
    unsigned short p4;
} R;
typedef struct {
    char p0[0xD0];
    int idx;
    int flag;
} Entry;
typedef struct {
    char p0[0x14];
    int v;
} Slot;

extern Entry D_003406B0;
extern Slot D_00340758;
extern Entry *D_PAL_L02_00216778;
extern void func_0B53B8(int a, unsigned int b, float c);
extern void func_0B5018(int a, R *r, float c);
extern int func_0AEF90(R *r);
extern void func_0B10A0(short a, short b, int c);
extern int func_138860(int a);
extern void func_0B1A08(short a, short b, int c, float d, float e);
extern void func_0B0468(short a, short b, int c, float d, float e);
extern void func_0AF5C0(int a);
extern void func_0C0D70(void *p);
extern int func_0C0D18(void *p);
extern void func_0B1DD8(void *p);
extern void func_0B1E10(void *p);
extern void func_13A508(int a, R *r, unsigned int c);

void func_0CA470(void)
{
    R r;
    Entry *e;

    func_0B53B8(0x36, -1, 0.0f);
    func_0B5018(0x205, &r, 0.0f);
    func_0B10A0(func_0AEF90(&r), r.u6, func_138860(0x16FA));
    func_0B5018(0x207, &r, 0.0f);
    func_0B1A08(r.u4, r.u6, func_138860(0x15FB), 0.75f, 0.75f);
    func_0B5018(0x201, &r, 0.0f);
    func_0B0468(r.x, r.u6, func_138860(0x16FB), 0.75f, 0.75f);
    func_0AF5C0(0);
    func_0C0D70(&D_003406B0);
    func_0AF5C0(1);
    e = (Entry *)func_0C0D18(&D_003406B0);
    if (e) {
        D_00340758.v = func_138860(e->idx);
        if (D_PAL_L02_00216778 != e) {
            func_0B1DD8(&D_00340758);
            D_PAL_L02_00216778 = e;
        }
        func_0B1E10(&D_00340758);
        if (e->flag) {
            func_0B5018(0x206, &r, 0.0f);
            func_13A508(0, &r, -1);
        }
    }
}
