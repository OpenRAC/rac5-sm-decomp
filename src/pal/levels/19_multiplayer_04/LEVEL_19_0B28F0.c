/* RAC5 role
 * Symbol: func_0B28F0
 * Name: DrawMarkedSelection
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list under heading 0x16FA and restarts the description when the
 *   selection changes. Shows a fading marker for flagged entries.
 * Evidence: func_0A8D30 returns the selection and func_111568 draws marker zero in
 *   rectangle 0x206. The flag's meaning is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B35E8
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

extern Entry D_00277270;
extern Slot D_00277318;
extern Entry *D_PAL_L19_001B0940;
extern void func_09CA28(int a, unsigned int b, float c);
extern void func_09C688(int a, R *r, float c);
extern int func_0965A0(R *r);
extern void func_098710(short a, short b, int c);
extern int func_10F9D0(int a);
extern void func_099078(short a, short b, int c, float d, float e);
extern void func_097AD8(short a, short b, int c, float d, float e);
extern void func_096C00(int a);
extern void func_0A8D88(void *p);
extern int func_0A8D30(void *p);
extern void func_099448(void *p);
extern void func_099480(void *p);
extern void func_111568(int a, R *r, unsigned int c);

void func_0B28F0(void)
{
    R r;
    Entry *e;

    func_09CA28(0x36, -1, 0.0f);
    func_09C688(0x205, &r, 0.0f);
    func_098710(func_0965A0(&r), r.u6, func_10F9D0(0x16FA));
    func_09C688(0x207, &r, 0.0f);
    func_099078(r.u4, r.u6, func_10F9D0(0x15FB), 0.75f, 0.75f);
    func_09C688(0x201, &r, 0.0f);
    func_097AD8(r.x, r.u6, func_10F9D0(0x16FB), 0.75f, 0.75f);
    func_096C00(0);
    func_0A8D88(&D_00277270);
    func_096C00(1);
    e = (Entry *)func_0A8D30(&D_00277270);
    if (e) {
        D_00277318.v = func_10F9D0(e->idx);
        if (D_PAL_L19_001B0940 != e) {
            func_099448(&D_00277318);
            D_PAL_L19_001B0940 = e;
        }
        func_099480(&D_00277318);
        if (e->flag) {
            func_09C688(0x206, &r, 0.0f);
            func_111568(0, &r, -1);
        }
    }
}
