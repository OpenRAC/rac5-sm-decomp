/* RAC5 role
 * Symbol: func_0BA900
 * Name: DrawMarkedSelection
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list under heading 0x16FA and restarts the description when the
 *   selection changes. Shows a fading marker for flagged entries.
 * Evidence: func_0B11A0 returns the selection and func_1258D0 draws marker zero in
 *   rectangle 0x206. The flag's meaning is unknown.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BB5F0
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

extern Entry D_002FA5F0;
extern Slot D_002FA698;
extern Entry *D_PAL_L23_001D4AB8;
extern void func_0A5818(int a, unsigned int b, float c);
extern void func_0A5478(int a, R *r, float c);
extern int func_09F3F0(R *r);
extern void func_0A1500(short a, short b, int c);
extern int func_123C28(int a);
extern void func_0A1E68(short a, short b, int c, float d, float e);
extern void func_0A08C8(short a, short b, int c, float d, float e);
extern void func_09FA20(int a);
extern void func_0B11F8(void *p);
extern int func_0B11A0(void *p);
extern void func_0A2238(void *p);
extern void func_0A2270(void *p);
extern void func_1258D0(int a, R *r, unsigned int c);

void func_0BA900(void)
{
    R r;
    Entry *e;

    func_0A5818(0x36, -1, 0.0f);
    func_0A5478(0x205, &r, 0.0f);
    func_0A1500(func_09F3F0(&r), r.u6, func_123C28(0x16FA));
    func_0A5478(0x207, &r, 0.0f);
    func_0A1E68(r.u4, r.u6, func_123C28(0x15FB), 0.75f, 0.75f);
    func_0A5478(0x201, &r, 0.0f);
    func_0A08C8(r.x, r.u6, func_123C28(0x16FB), 0.75f, 0.75f);
    func_09FA20(0);
    func_0B11F8(&D_002FA5F0);
    func_09FA20(1);
    e = (Entry *)func_0B11A0(&D_002FA5F0);
    if (e) {
        D_002FA698.v = func_123C28(e->idx);
        if (D_PAL_L23_001D4AB8 != e) {
            func_0A2238(&D_002FA698);
            D_PAL_L23_001D4AB8 = e;
        }
        func_0A2270(&D_002FA698);
        if (e->flag) {
            func_0A5478(0x206, &r, 0.0f);
            func_1258D0(0, &r, -1);
        }
    }
}
