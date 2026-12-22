/* RAC5 role
 * Symbol: func_097F30
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_096740 and func_096F50.
 * Evidence: func_0874F0 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_081438 reads one of them. D_0019A2B0 receives
 *   values from D_0012DD00 and D_0019A270 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x097F30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x097F30 */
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

extern int D_0010D22C;
extern int D_0010D240;
extern float D_0010D214;
extern int D_0010D224;
extern Rec7 *D_0010D228;
extern int D_0010D220;
extern int D_0010D23C;
extern int D_0010D230;
extern int D_0010D238;
extern int D_0010D234;
extern int D_0010D204;
extern int D_0010D208;
extern Cfg *D_00104194;
extern Ctx D_0013BA10;
extern float D_0012DD00[16];
extern float D_0019A2B0[16];
extern int D_0019A2F4;
extern float D_0019A270[16];
extern int D_0019A250[4];
extern int D_0019A260[4];

extern void func_0F7B50(void);
extern int func_0874F0(unsigned int id, int *out, float v);
extern int func_081438(char *record);
extern void func_030798(void *object, int enable);
extern int func_0298E0(int a, int b);
extern int func_029A68(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_096740(void);
extern void func_096F50(void);

void func_097F30(void)
{
    float z;

    D_0010D22C = 0;
    D_0010D240 = 0;
    func_0F7B50();
    D_0010D214 = 0.0f;
    z = D_0010D214;
    D_0010D204 = 2;
    D_0010D208 = 2;
    D_0010D23C = 0;
    D_0010D230 = 0;
    D_0010D238 = 0;
    D_0010D234 = 0;
    func_0874F0(D_0010D224 + 0x159, D_0019A250, z);
    func_0874F0((unsigned int)&D_0010D228[D_0010D224], D_0019A260, z);
    D_0010D220 = func_081438((char *)D_0019A250);
    func_030798(&D_0013BA10, 1);
    D_0013BA10.flags &= ~((u64)1 << 50);
    D_0013BA10.child->v74 = D_0013BA10.v10C;
    if (D_00104194->flag != 0) {
        func_0298E0(0, 1);
        func_029A68();
    }
    D_0019A2F4 = 0;
    D_0019A2B0[12] = 0.115f;
    D_0019A2B0[8] = D_0012DD00[8];
    D_0019A2B0[9] = D_0012DD00[9];
    D_0019A2B0[11] = D_0012DD00[11];
    D_0019A2B0[1] = D_0012DD00[1];
    D_0019A2B0[2] = D_0012DD00[2];
    D_0019A2B0[3] = D_0012DD00[3];
    D_0019A2B0[4] = D_0012DD00[4];
    D_0019A2B0[6] = D_0012DD00[6];
    D_0019A2B0[7] = D_0012DD00[7];
    D_0019A2B0[15] = D_0012DD00[15];
    D_0019A2B0[0] = 1.0f;
    D_0019A2B0[10] = 1.0f;
    D_0019A2B0[14] = z;
    D_0019A2B0[13] = z;
    D_0019A2B0[5] = 1.0f;
    memset(D_0019A270, 0, 0x40);
    D_0019A270[5] = 1.0f;
    D_0019A270[0] = 1.0f;
    D_0019A270[10] = 1.0f;
    func_096740();
    func_096F50();
}
