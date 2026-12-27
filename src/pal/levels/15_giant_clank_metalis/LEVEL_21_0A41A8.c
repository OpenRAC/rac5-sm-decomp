/* RAC5 role
 * Symbol: func_0A41A8
 * Name: DrawMarkedSelection
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list under heading 0x16FA and restarts the description when the
 *   selection changes. Shows a fading marker for flagged entries.
 * Evidence: func_09AA50 returns the selection and func_0F3020 draws marker zero in
 *   rectangle 0x206. The flag's meaning is unknown.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A4E58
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

extern Entry D_002409F0;
extern Slot D_00240A98;
extern Entry *D_PAL_L21_00156638;
extern void func_08F370(int a, unsigned int b, float c);
extern void func_08EFD0(int a, R *r, float c);
extern int func_088F48(R *r);
extern void func_08B058(short a, short b, int c);
extern int func_0F1378(int a);
extern void func_08B9C0(short a, short b, int c, float d, float e);
extern void func_08A420(short a, short b, int c, float d, float e);
extern void func_089578(int a);
extern void func_09AAA8(void *p);
extern int func_09AA50(void *p);
extern void func_08BD90(void *p);
extern void func_08BDC8(void *p);
extern void func_0F3020(int a, R *r, unsigned int c);

void func_0A41A8(void)
{
    R r;
    Entry *e;

    func_08F370(0x36, -1, 0.0f);
    func_08EFD0(0x205, &r, 0.0f);
    func_08B058(func_088F48(&r), r.u6, func_0F1378(0x16FA));
    func_08EFD0(0x207, &r, 0.0f);
    func_08B9C0(r.u4, r.u6, func_0F1378(0x15FB), 0.75f, 0.75f);
    func_08EFD0(0x201, &r, 0.0f);
    func_08A420(r.x, r.u6, func_0F1378(0x16FB), 0.75f, 0.75f);
    func_089578(0);
    func_09AAA8(&D_002409F0);
    func_089578(1);
    e = (Entry *)func_09AA50(&D_002409F0);
    if (e) {
        D_00240A98.v = func_0F1378(e->idx);
        if (D_PAL_L21_00156638 != e) {
            func_08BD90(&D_00240A98);
            D_PAL_L21_00156638 = e;
        }
        func_08BDC8(&D_00240A98);
        if (e->flag) {
            func_08EFD0(0x206, &r, 0.0f);
            func_0F3020(0, &r, -1);
        }
    }
}
