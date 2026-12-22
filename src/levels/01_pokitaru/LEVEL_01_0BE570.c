/* RAC5 role
 * Symbol: func_0BE570
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0BCD80 and func_0BD590.
 * Evidence: func_0AE708 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0A86B0 reads one of them. D_00328B30 receives
 *   values from D_00217DC0 and D_00328AF0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0BE570; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0BE570 */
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

extern int D_001FCACC;
extern int D_001FCAE0;
extern float D_001FCAB4;
extern int D_001FCAC4;
extern Rec7 *D_001FCAC8;
extern int D_001FCAC0;
extern int D_001FCADC;
extern int D_001FCAD0;
extern int D_001FCAD8;
extern int D_001FCAD4;
extern int D_001FCAA4;
extern int D_001FCAA8;
extern Cfg *D_001F3FAC;
extern Ctx D_00235140;
extern float D_00217DC0[16];
extern float D_00328B30[16];
extern int D_00328B74;
extern float D_00328AF0[16];
extern int D_00328AD0[4];
extern int D_00328AE0[4];

extern void func_1C70D0(void);
extern int func_0AE708(unsigned int id, int *out, float v);
extern int func_0A86B0(char *record);
extern void func_03A040(void *object, int enable);
extern int func_02F5C8(int a, int b);
extern int func_02F750(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0BCD80(void);
extern void func_0BD590(void);

void func_0BE570(void)
{
    float z;

    D_001FCACC = 0;
    D_001FCAE0 = 0;
    func_1C70D0();
    D_001FCAB4 = 0.0f;
    z = D_001FCAB4;
    D_001FCAA4 = 2;
    D_001FCAA8 = 2;
    D_001FCADC = 0;
    D_001FCAD0 = 0;
    D_001FCAD8 = 0;
    D_001FCAD4 = 0;
    func_0AE708(D_001FCAC4 + 0x159, D_00328AD0, z);
    func_0AE708((unsigned int)&D_001FCAC8[D_001FCAC4], D_00328AE0, z);
    D_001FCAC0 = func_0A86B0((char *)D_00328AD0);
    func_03A040(&D_00235140, 1);
    D_00235140.flags &= ~((u64)1 << 50);
    D_00235140.child->v74 = D_00235140.v10C;
    if (D_001F3FAC->flag != 0) {
        func_02F5C8(0, 1);
        func_02F750();
    }
    D_00328B74 = 0;
    D_00328B30[12] = 0.115f;
    D_00328B30[8] = D_00217DC0[8];
    D_00328B30[9] = D_00217DC0[9];
    D_00328B30[11] = D_00217DC0[11];
    D_00328B30[1] = D_00217DC0[1];
    D_00328B30[2] = D_00217DC0[2];
    D_00328B30[3] = D_00217DC0[3];
    D_00328B30[4] = D_00217DC0[4];
    D_00328B30[6] = D_00217DC0[6];
    D_00328B30[7] = D_00217DC0[7];
    D_00328B30[15] = D_00217DC0[15];
    D_00328B30[0] = 1.0f;
    D_00328B30[10] = 1.0f;
    D_00328B30[14] = z;
    D_00328B30[13] = z;
    D_00328B30[5] = 1.0f;
    memset(D_00328AF0, 0, 0x40);
    D_00328AF0[5] = 1.0f;
    D_00328AF0[0] = 1.0f;
    D_00328AF0[10] = 1.0f;
    func_0BCD80();
    func_0BD590();
}
