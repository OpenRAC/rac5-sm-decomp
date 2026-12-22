/* RAC5 role
 * Symbol: func_0ACF40
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0AB750 and func_0ABF60.
 * Evidence: func_09C2F0 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_096238 reads one of them. D_00267D70 receives
 *   values from D_001C0100 and D_00267D30 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0ACF40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0ACF40 */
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

extern int D_0019E14C;
extern int D_0019E160;
extern float D_0019E134;
extern int D_0019E144;
extern Rec7 *D_0019E148;
extern int D_0019E140;
extern int D_0019E15C;
extern int D_0019E150;
extern int D_0019E158;
extern int D_0019E154;
extern int D_0019E124;
extern int D_0019E128;
extern Cfg *D_001950B4;
extern Ctx D_001D5390;
extern float D_001C0100[16];
extern float D_00267D70[16];
extern int D_00267DB4;
extern float D_00267D30[16];
extern int D_00267D10[4];
extern int D_00267D20[4];

extern void func_172F28(void);
extern int func_09C2F0(unsigned int id, int *out, float v);
extern int func_096238(char *record);
extern void func_035CF8(void *object, int enable);
extern int func_02C758(int a, int b);
extern int func_02C8E0(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0AB750(void);
extern void func_0ABF60(void);

void func_0ACF40(void)
{
    float z;

    D_0019E14C = 0;
    D_0019E160 = 0;
    func_172F28();
    D_0019E134 = 0.0f;
    z = D_0019E134;
    D_0019E124 = 2;
    D_0019E128 = 2;
    D_0019E15C = 0;
    D_0019E150 = 0;
    D_0019E158 = 0;
    D_0019E154 = 0;
    func_09C2F0(D_0019E144 + 0x159, D_00267D10, z);
    func_09C2F0((unsigned int)&D_0019E148[D_0019E144], D_00267D20, z);
    D_0019E140 = func_096238((char *)D_00267D10);
    func_035CF8(&D_001D5390, 1);
    D_001D5390.flags &= ~((u64)1 << 50);
    D_001D5390.child->v74 = D_001D5390.v10C;
    if (D_001950B4->flag != 0) {
        func_02C758(0, 1);
        func_02C8E0();
    }
    D_00267DB4 = 0;
    D_00267D70[12] = 0.115f;
    D_00267D70[8] = D_001C0100[8];
    D_00267D70[9] = D_001C0100[9];
    D_00267D70[11] = D_001C0100[11];
    D_00267D70[1] = D_001C0100[1];
    D_00267D70[2] = D_001C0100[2];
    D_00267D70[3] = D_001C0100[3];
    D_00267D70[4] = D_001C0100[4];
    D_00267D70[6] = D_001C0100[6];
    D_00267D70[7] = D_001C0100[7];
    D_00267D70[15] = D_001C0100[15];
    D_00267D70[0] = 1.0f;
    D_00267D70[10] = 1.0f;
    D_00267D70[14] = z;
    D_00267D70[13] = z;
    D_00267D70[5] = 1.0f;
    memset(D_00267D30, 0, 0x40);
    D_00267D30[5] = 1.0f;
    D_00267D30[0] = 1.0f;
    D_00267D30[10] = 1.0f;
    func_0AB750();
    func_0ABF60();
}
