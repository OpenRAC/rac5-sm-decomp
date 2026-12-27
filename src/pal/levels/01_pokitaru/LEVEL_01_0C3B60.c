/* RAC5 role
 * Symbol: func_0C3B60
 * Name: DrawMarkedSelection
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list under heading 0x16FA and restarts the description when the
 *   selection changes. Shows a fading marker for flagged entries.
 * Evidence: func_0BA408 returns the selection and func_134158 draws marker zero in
 *   rectangle 0x206. The flag's meaning is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C48C0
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

extern Entry D_003291B0;
extern Slot D_00329258;
extern Entry *D_PAL_L01_00201738;
extern void func_0AEAA8(int a, unsigned int b, float c);
extern void func_0AE708(int a, R *r, float c);
extern int func_0A8680(R *r);
extern void func_0AA790(short a, short b, int c);
extern int func_1324B0(int a);
extern void func_0AB0F8(short a, short b, int c, float d, float e);
extern void func_0A9B58(short a, short b, int c, float d, float e);
extern void func_0A8CB0(int a);
extern void func_0BA460(void *p);
extern int func_0BA408(void *p);
extern void func_0AB4C8(void *p);
extern void func_0AB500(void *p);
extern void func_134158(int a, R *r, unsigned int c);

void func_0C3B60(void)
{
    R r;
    Entry *e;

    func_0AEAA8(0x36, -1, 0.0f);
    func_0AE708(0x205, &r, 0.0f);
    func_0AA790(func_0A8680(&r), r.u6, func_1324B0(0x16FA));
    func_0AE708(0x207, &r, 0.0f);
    func_0AB0F8(r.u4, r.u6, func_1324B0(0x15FB), 0.75f, 0.75f);
    func_0AE708(0x201, &r, 0.0f);
    func_0A9B58(r.x, r.u6, func_1324B0(0x16FB), 0.75f, 0.75f);
    func_0A8CB0(0);
    func_0BA460(&D_003291B0);
    func_0A8CB0(1);
    e = (Entry *)func_0BA408(&D_003291B0);
    if (e) {
        D_00329258.v = func_1324B0(e->idx);
        if (D_PAL_L01_00201738 != e) {
            func_0AB4C8(&D_00329258);
            D_PAL_L01_00201738 = e;
        }
        func_0AB500(&D_00329258);
        if (e->flag) {
            func_0AE708(0x206, &r, 0.0f);
            func_134158(0, &r, -1);
        }
    }
}
