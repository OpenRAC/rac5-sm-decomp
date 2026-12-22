/* RAC5 role
 * Symbol: func_0BB820
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0BA030 and func_0BA840.
 * Evidence: func_0AB9B8 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0A5960 reads one of them. D_003102B0 receives
 *   values from D_002019C0 and D_00310270 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BB820; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BB820 */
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

extern int D_001E68CC;
extern int D_001E68E0;
extern float D_001E68B4;
extern int D_001E68C4;
extern Rec7 *D_001E68C8;
extern int D_001E68C0;
extern int D_001E68DC;
extern int D_001E68D0;
extern int D_001E68D8;
extern int D_001E68D4;
extern int D_001E68A4;
extern int D_001E68A8;
extern Cfg *D_001DDDAC;
extern Ctx D_0021C8C0;
extern float D_002019C0[16];
extern float D_003102B0[16];
extern int D_003102F4;
extern float D_00310270[16];
extern int D_00310250[4];
extern int D_00310260[4];

extern void func_1AD5F0(void);
extern int func_0AB9B8(unsigned int id, int *out, float v);
extern int func_0A5960(char *record);
extern void func_036848(void *object, int enable);
extern int func_02E428(int a, int b);
extern int func_02E5B0(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0BA030(void);
extern void func_0BA840(void);

void func_0BB820(void)
{
    float z;

    D_001E68CC = 0;
    D_001E68E0 = 0;
    func_1AD5F0();
    D_001E68B4 = 0.0f;
    z = D_001E68B4;
    D_001E68A4 = 2;
    D_001E68A8 = 2;
    D_001E68DC = 0;
    D_001E68D0 = 0;
    D_001E68D8 = 0;
    D_001E68D4 = 0;
    func_0AB9B8(D_001E68C4 + 0x159, D_00310250, z);
    func_0AB9B8((unsigned int)&D_001E68C8[D_001E68C4], D_00310260, z);
    D_001E68C0 = func_0A5960((char *)D_00310250);
    func_036848(&D_0021C8C0, 1);
    D_0021C8C0.flags &= ~((u64)1 << 50);
    D_0021C8C0.child->v74 = D_0021C8C0.v10C;
    if (D_001DDDAC->flag != 0) {
        func_02E428(0, 1);
        func_02E5B0();
    }
    D_003102F4 = 0;
    D_003102B0[12] = 0.115f;
    D_003102B0[8] = D_002019C0[8];
    D_003102B0[9] = D_002019C0[9];
    D_003102B0[11] = D_002019C0[11];
    D_003102B0[1] = D_002019C0[1];
    D_003102B0[2] = D_002019C0[2];
    D_003102B0[3] = D_002019C0[3];
    D_003102B0[4] = D_002019C0[4];
    D_003102B0[6] = D_002019C0[6];
    D_003102B0[7] = D_002019C0[7];
    D_003102B0[15] = D_002019C0[15];
    D_003102B0[0] = 1.0f;
    D_003102B0[10] = 1.0f;
    D_003102B0[14] = z;
    D_003102B0[13] = z;
    D_003102B0[5] = 1.0f;
    memset(D_00310270, 0, 0x40);
    D_00310270[5] = 1.0f;
    D_00310270[0] = 1.0f;
    D_00310270[10] = 1.0f;
    func_0BA030();
    func_0BA840();
}
