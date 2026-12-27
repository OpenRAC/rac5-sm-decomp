/* RAC5 role
 * Symbol: func_0C0E10
 * Name: DrawMarkedSelection
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list under heading 0x16FA and restarts the description when the
 *   selection changes. Shows a fading marker for flagged entries.
 * Evidence: func_0B76B8 returns the selection and func_12D0F0 draws marker zero in
 *   rectangle 0x206. The flag's meaning is unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C1B70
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

extern Entry D_00310930;
extern Slot D_003109D8;
extern Entry *D_PAL_L09_001EB5B8;
extern void func_0ABD58(int a, unsigned int b, float c);
extern void func_0AB9B8(int a, R *r, float c);
extern int func_0A5930(R *r);
extern void func_0A7A40(short a, short b, int c);
extern int func_12B448(int a);
extern void func_0A83A8(short a, short b, int c, float d, float e);
extern void func_0A6E08(short a, short b, int c, float d, float e);
extern void func_0A5F60(int a);
extern void func_0B7710(void *p);
extern int func_0B76B8(void *p);
extern void func_0A8778(void *p);
extern void func_0A87B0(void *p);
extern void func_12D0F0(int a, R *r, unsigned int c);

void func_0C0E10(void)
{
    R r;
    Entry *e;

    func_0ABD58(0x36, -1, 0.0f);
    func_0AB9B8(0x205, &r, 0.0f);
    func_0A7A40(func_0A5930(&r), r.u6, func_12B448(0x16FA));
    func_0AB9B8(0x207, &r, 0.0f);
    func_0A83A8(r.u4, r.u6, func_12B448(0x15FB), 0.75f, 0.75f);
    func_0AB9B8(0x201, &r, 0.0f);
    func_0A6E08(r.x, r.u6, func_12B448(0x16FB), 0.75f, 0.75f);
    func_0A5F60(0);
    func_0B7710(&D_00310930);
    func_0A5F60(1);
    e = (Entry *)func_0B76B8(&D_00310930);
    if (e) {
        D_003109D8.v = func_12B448(e->idx);
        if (D_PAL_L09_001EB5B8 != e) {
            func_0A8778(&D_003109D8);
            D_PAL_L09_001EB5B8 = e;
        }
        func_0A87B0(&D_003109D8);
        if (e->flag) {
            func_0AB9B8(0x206, &r, 0.0f);
            func_12D0F0(0, &r, -1);
        }
    }
}
