/* RAC5 role
 * Symbol: func_0ADA00
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0AC210 and func_0ACA20.
 * Evidence: func_09CDF8 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_096D40 reads one of them. D_00276A70 receives
 *   values from D_001CCC80 and D_00276A30 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0ADA00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0ADA00 */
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

extern int D_001AAB4C;
extern int D_001AAB60;
extern float D_001AAB34;
extern int D_001AAB44;
extern Rec7 *D_001AAB48;
extern int D_001AAB40;
extern int D_001AAB5C;
extern int D_001AAB50;
extern int D_001AAB58;
extern int D_001AAB54;
extern int D_001AAB24;
extern int D_001AAB28;
extern Cfg *D_001A1AB4;
extern Ctx D_001E4090;
extern float D_001CCC80[16];
extern float D_00276A70[16];
extern int D_00276AB4;
extern float D_00276A30[16];
extern int D_00276A10[4];
extern int D_00276A20[4];

extern void func_17F8E0(void);
extern int func_09CDF8(unsigned int id, int *out, float v);
extern int func_096D40(char *record);
extern void func_0363B0(void *object, int enable);
extern int func_02CDD8(int a, int b);
extern int func_02CF60(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0AC210(void);
extern void func_0ACA20(void);

void func_0ADA00(void)
{
    float z;

    D_001AAB4C = 0;
    D_001AAB60 = 0;
    func_17F8E0();
    D_001AAB34 = 0.0f;
    z = D_001AAB34;
    D_001AAB24 = 2;
    D_001AAB28 = 2;
    D_001AAB5C = 0;
    D_001AAB50 = 0;
    D_001AAB58 = 0;
    D_001AAB54 = 0;
    func_09CDF8(D_001AAB44 + 0x159, D_00276A10, z);
    func_09CDF8((unsigned int)&D_001AAB48[D_001AAB44], D_00276A20, z);
    D_001AAB40 = func_096D40((char *)D_00276A10);
    func_0363B0(&D_001E4090, 1);
    D_001E4090.flags &= ~((u64)1 << 50);
    D_001E4090.child->v74 = D_001E4090.v10C;
    if (D_001A1AB4->flag != 0) {
        func_02CDD8(0, 1);
        func_02CF60();
    }
    D_00276AB4 = 0;
    D_00276A70[12] = 0.115f;
    D_00276A70[8] = D_001CCC80[8];
    D_00276A70[9] = D_001CCC80[9];
    D_00276A70[11] = D_001CCC80[11];
    D_00276A70[1] = D_001CCC80[1];
    D_00276A70[2] = D_001CCC80[2];
    D_00276A70[3] = D_001CCC80[3];
    D_00276A70[4] = D_001CCC80[4];
    D_00276A70[6] = D_001CCC80[6];
    D_00276A70[7] = D_001CCC80[7];
    D_00276A70[15] = D_001CCC80[15];
    D_00276A70[0] = 1.0f;
    D_00276A70[10] = 1.0f;
    D_00276A70[14] = z;
    D_00276A70[13] = z;
    D_00276A70[5] = 1.0f;
    memset(D_00276A30, 0, 0x40);
    D_00276A30[5] = 1.0f;
    D_00276A30[0] = 1.0f;
    D_00276A30[10] = 1.0f;
    func_0AC210();
    func_0ACA20();
}
