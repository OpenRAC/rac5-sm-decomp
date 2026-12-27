/* RAC5 role
 * Symbol: func_0C3948
 * Name: DrawMarkedSelection
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list under heading 0x16FA and restarts the description when the
 *   selection changes. Shows a fading marker for flagged entries.
 * Evidence: func_0BA1F0 returns the selection and func_132520 draws marker zero in
 *   rectangle 0x206. The flag's meaning is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C46A8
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

extern Entry D_00344030;
extern Slot D_003440D8;
extern Entry *D_PAL_L03_00219EB8;
extern void func_0AE828(int a, unsigned int b, float c);
extern void func_0AE488(int a, R *r, float c);
extern int func_0A8400(R *r);
extern void func_0AA510(short a, short b, int c);
extern int func_130878(int a);
extern void func_0AAE78(short a, short b, int c, float d, float e);
extern void func_0A98D8(short a, short b, int c, float d, float e);
extern void func_0A8A30(int a);
extern void func_0BA248(void *p);
extern int func_0BA1F0(void *p);
extern void func_0AB248(void *p);
extern void func_0AB280(void *p);
extern void func_132520(int a, R *r, unsigned int c);

void func_0C3948(void)
{
    R r;
    Entry *e;

    func_0AE828(0x36, -1, 0.0f);
    func_0AE488(0x205, &r, 0.0f);
    func_0AA510(func_0A8400(&r), r.u6, func_130878(0x16FA));
    func_0AE488(0x207, &r, 0.0f);
    func_0AAE78(r.u4, r.u6, func_130878(0x15FB), 0.75f, 0.75f);
    func_0AE488(0x201, &r, 0.0f);
    func_0A98D8(r.x, r.u6, func_130878(0x16FB), 0.75f, 0.75f);
    func_0A8A30(0);
    func_0BA248(&D_00344030);
    func_0A8A30(1);
    e = (Entry *)func_0BA1F0(&D_00344030);
    if (e) {
        D_003440D8.v = func_130878(e->idx);
        if (D_PAL_L03_00219EB8 != e) {
            func_0AB248(&D_003440D8);
            D_PAL_L03_00219EB8 = e;
        }
        func_0AB280(&D_003440D8);
        if (e->flag) {
            func_0AE488(0x206, &r, 0.0f);
            func_132520(0, &r, -1);
        }
    }
}
