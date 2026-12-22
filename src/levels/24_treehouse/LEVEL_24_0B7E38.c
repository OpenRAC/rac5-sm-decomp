/* RAC5 role
 * Symbol: func_0B7E38
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0B6648 and func_0B6E58.
 * Evidence: func_0A7F80 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0A1F28 reads one of them. D_002F49F0 receives
 *   values from D_001E8B40 and D_002F49B0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B7E38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B7E38 */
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

extern int D_001CD74C;
extern int D_001CD760;
extern float D_001CD734;
extern int D_001CD744;
extern Rec7 *D_001CD748;
extern int D_001CD740;
extern int D_001CD75C;
extern int D_001CD750;
extern int D_001CD758;
extern int D_001CD754;
extern int D_001CD724;
extern int D_001CD728;
extern Cfg *D_001C4C2C;
extern Ctx D_00201040;
extern float D_001E8B40[16];
extern float D_002F49F0[16];
extern int D_002F4A34;
extern float D_002F49B0[16];
extern int D_002F4990[4];
extern int D_002F49A0[4];

extern void func_19B380(void);
extern int func_0A7F80(unsigned int id, int *out, float v);
extern int func_0A1F28(char *record);
extern void func_033138(void *object, int enable);
extern int func_02CB08(int a, int b);
extern int func_02CC90(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0B6648(void);
extern void func_0B6E58(void);

void func_0B7E38(void)
{
    float z;

    D_001CD74C = 0;
    D_001CD760 = 0;
    func_19B380();
    D_001CD734 = 0.0f;
    z = D_001CD734;
    D_001CD724 = 2;
    D_001CD728 = 2;
    D_001CD75C = 0;
    D_001CD750 = 0;
    D_001CD758 = 0;
    D_001CD754 = 0;
    func_0A7F80(D_001CD744 + 0x159, D_002F4990, z);
    func_0A7F80((unsigned int)&D_001CD748[D_001CD744], D_002F49A0, z);
    D_001CD740 = func_0A1F28((char *)D_002F4990);
    func_033138(&D_00201040, 1);
    D_00201040.flags &= ~((u64)1 << 50);
    D_00201040.child->v74 = D_00201040.v10C;
    if (D_001C4C2C->flag != 0) {
        func_02CB08(0, 1);
        func_02CC90();
    }
    D_002F4A34 = 0;
    D_002F49F0[12] = 0.115f;
    D_002F49F0[8] = D_001E8B40[8];
    D_002F49F0[9] = D_001E8B40[9];
    D_002F49F0[11] = D_001E8B40[11];
    D_002F49F0[1] = D_001E8B40[1];
    D_002F49F0[2] = D_001E8B40[2];
    D_002F49F0[3] = D_001E8B40[3];
    D_002F49F0[4] = D_001E8B40[4];
    D_002F49F0[6] = D_001E8B40[6];
    D_002F49F0[7] = D_001E8B40[7];
    D_002F49F0[15] = D_001E8B40[15];
    D_002F49F0[0] = 1.0f;
    D_002F49F0[10] = 1.0f;
    D_002F49F0[14] = z;
    D_002F49F0[13] = z;
    D_002F49F0[5] = 1.0f;
    memset(D_002F49B0, 0, 0x40);
    D_002F49B0[5] = 1.0f;
    D_002F49B0[0] = 1.0f;
    D_002F49B0[10] = 1.0f;
    func_0B6648();
    func_0B6E58();
}
