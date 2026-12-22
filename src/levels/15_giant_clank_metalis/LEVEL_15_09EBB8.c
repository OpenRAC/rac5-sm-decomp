/* RAC5 role
 * Symbol: func_09EBB8
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_09D3C8 and func_09DBD8.
 * Evidence: func_08EFD0 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_088F78 reads one of them. D_00240370 receives
 *   values from D_0016C540 and D_00240330 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09EBB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x09EBB8 */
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

extern int D_0015174C;
extern int D_00151760;
extern float D_00151734;
extern int D_00151744;
extern Rec7 *D_00151748;
extern int D_00151740;
extern int D_0015175C;
extern int D_00151750;
extern int D_00151758;
extern int D_00151754;
extern int D_00151724;
extern int D_00151728;
extern Cfg *D_00148C2C;
extern Ctx D_0017D2C0;
extern float D_0016C540[16];
extern float D_00240370[16];
extern int D_002403B4;
extern float D_00240330[16];
extern int D_00240310[4];
extern int D_00240320[4];

extern void func_0F4F10(void);
extern int func_08EFD0(unsigned int id, int *out, float v);
extern int func_088F78(char *record);
extern void func_02E908(void *object, int enable);
extern int func_028B50(int a, int b);
extern int func_028CD8(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_09D3C8(void);
extern void func_09DBD8(void);

void func_09EBB8(void)
{
    float z;

    D_0015174C = 0;
    D_00151760 = 0;
    func_0F4F10();
    D_00151734 = 0.0f;
    z = D_00151734;
    D_00151724 = 2;
    D_00151728 = 2;
    D_0015175C = 0;
    D_00151750 = 0;
    D_00151758 = 0;
    D_00151754 = 0;
    func_08EFD0(D_00151744 + 0x159, D_00240310, z);
    func_08EFD0((unsigned int)&D_00151748[D_00151744], D_00240320, z);
    D_00151740 = func_088F78((char *)D_00240310);
    func_02E908(&D_0017D2C0, 1);
    D_0017D2C0.flags &= ~((u64)1 << 50);
    D_0017D2C0.child->v74 = D_0017D2C0.v10C;
    if (D_00148C2C->flag != 0) {
        func_028B50(0, 1);
        func_028CD8();
    }
    D_002403B4 = 0;
    D_00240370[12] = 0.115f;
    D_00240370[8] = D_0016C540[8];
    D_00240370[9] = D_0016C540[9];
    D_00240370[11] = D_0016C540[11];
    D_00240370[1] = D_0016C540[1];
    D_00240370[2] = D_0016C540[2];
    D_00240370[3] = D_0016C540[3];
    D_00240370[4] = D_0016C540[4];
    D_00240370[6] = D_0016C540[6];
    D_00240370[7] = D_0016C540[7];
    D_00240370[15] = D_0016C540[15];
    D_00240370[0] = 1.0f;
    D_00240370[10] = 1.0f;
    D_00240370[14] = z;
    D_00240370[13] = z;
    D_00240370[5] = 1.0f;
    memset(D_00240330, 0, 0x40);
    D_00240330[5] = 1.0f;
    D_00240330[0] = 1.0f;
    D_00240330[10] = 1.0f;
    func_09D3C8();
    func_09DBD8();
}
