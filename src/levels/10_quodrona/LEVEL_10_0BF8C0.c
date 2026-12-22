/* RAC5 role
 * Symbol: func_0BF8C0
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0BE0D0 and func_0BE8E0.
 * Evidence: func_0AF820 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0A97C8 reads one of them. D_00331F30 receives
 *   values from D_00220D40 and D_00331EF0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0BF8C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0BF8C0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u64;

typedef struct {
    u8 b[7];
} Rec7;

typedef struct {
    char pad0[0x74];
    short v74;
} Child;

typedef struct {
    char pad0[0x10C];
    u16 v10C;
    char pad10E[0x48E];
    Child *child;
    char pad5A0[0x3C0];
    u64 flags;
} Ctx;

typedef struct {
    char pad0[0x1C7E];
    signed char flag;
} Cfg;

extern int D_00205ACC;
extern int D_00205AE0;
extern float D_00205AB4;
extern int D_00205AC4;
extern Rec7 *D_00205AC8;
extern int D_00205AC0;
extern int D_00205ADC;
extern int D_00205AD0;
extern int D_00205AD8;
extern int D_00205AD4;
extern int D_00205AA4;
extern int D_00205AA8;
extern Cfg *D_001FCFAC;
extern Ctx D_0023E540;
extern float D_00220D40[16];
extern float D_00331F30[16];
extern int D_00331F74;
extern float D_00331EF0[16];
extern int D_00331ED0[4];
extern int D_00331EE0[4];

extern void func_1CA978(void);
extern int func_0AF820(unsigned int id, int *out, float v);
extern int func_0A97C8(char *record);
extern void func_038A50(void *object, int enable);
extern int func_02F450(int a, int b);
extern int func_02F5D8(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0BE0D0(void);
extern void func_0BE8E0(void);

void func_0BF8C0(void)
{
    float z;

    D_00205ACC = 0;
    D_00205AE0 = 0;
    func_1CA978();
    D_00205AB4 = 0.0f;
    z = D_00205AB4;
    D_00205AA4 = 2;
    D_00205AA8 = 2;
    D_00205ADC = 0;
    D_00205AD0 = 0;
    D_00205AD8 = 0;
    D_00205AD4 = 0;
    func_0AF820(D_00205AC4 + 0x159, D_00331ED0, z);
    func_0AF820((unsigned int)&D_00205AC8[D_00205AC4], D_00331EE0, z);
    D_00205AC0 = func_0A97C8((char *)D_00331ED0);
    func_038A50(&D_0023E540, 1);
    D_0023E540.flags &= ~((u64)1 << 50);
    D_0023E540.child->v74 = D_0023E540.v10C;
    if (D_001FCFAC->flag != 0) {
        func_02F450(0, 1);
        func_02F5D8();
    }
    D_00331F74 = 0;
    D_00331F30[12] = 0.115f;
    D_00331F30[8] = D_00220D40[8];
    D_00331F30[9] = D_00220D40[9];
    D_00331F30[11] = D_00220D40[11];
    D_00331F30[1] = D_00220D40[1];
    D_00331F30[2] = D_00220D40[2];
    D_00331F30[3] = D_00220D40[3];
    D_00331F30[4] = D_00220D40[4];
    D_00331F30[6] = D_00220D40[6];
    D_00331F30[7] = D_00220D40[7];
    D_00331F30[15] = D_00220D40[15];
    D_00331F30[0] = 1.0f;
    D_00331F30[10] = 1.0f;
    D_00331F30[14] = z;
    D_00331F30[13] = z;
    D_00331F30[5] = 1.0f;
    memset(D_00331EF0, 0, 0x40);
    D_00331EF0[5] = 1.0f;
    D_00331EF0[0] = 1.0f;
    D_00331EF0[10] = 1.0f;
    func_0BE0D0();
    func_0BE8E0();
}
