/* RAC5 role
 * Symbol: func_0C4E80
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0C3690 and func_0C3EA0.
 * Evidence: func_0B5018 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0AEFC0 reads one of them. D_00340030 receives
 *   values from D_0022CD40 and D_0033FFF0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C4E80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C4E80 */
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

extern int D_00211A8C;
extern int D_00211AA0;
extern float D_00211A74;
extern int D_00211A84;
extern Rec7 *D_00211A88;
extern int D_00211A80;
extern int D_00211A9C;
extern int D_00211A90;
extern int D_00211A98;
extern int D_00211A94;
extern int D_00211A64;
extern int D_00211A68;
extern Cfg *D_00208C2C;
extern Ctx D_0024C650;
extern float D_0022CD40[16];
extern float D_00340030[16];
extern int D_00340074;
extern float D_0033FFF0[16];
extern int D_0033FFD0[4];
extern int D_0033FFE0[4];

extern void func_1DC520(void);
extern int func_0B5018(unsigned int id, int *out, float v);
extern int func_0AEFC0(char *record);
extern void func_03EAE8(void *object, int enable);
extern int func_02FD88(int a, int b);
extern int func_02FF10(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0C3690(void);
extern void func_0C3EA0(void);

void func_0C4E80(void)
{
    float z;

    D_00211A8C = 0;
    D_00211AA0 = 0;
    func_1DC520();
    D_00211A74 = 0.0f;
    z = D_00211A74;
    D_00211A64 = 2;
    D_00211A68 = 2;
    D_00211A9C = 0;
    D_00211A90 = 0;
    D_00211A98 = 0;
    D_00211A94 = 0;
    func_0B5018(D_00211A84 + 0x159, D_0033FFD0, z);
    func_0B5018((unsigned int)&D_00211A88[D_00211A84], D_0033FFE0, z);
    D_00211A80 = func_0AEFC0((char *)D_0033FFD0);
    func_03EAE8(&D_0024C650, 1);
    D_0024C650.flags &= ~((u64)1 << 50);
    D_0024C650.child->v74 = D_0024C650.v10C;
    if (D_00208C2C->flag != 0) {
        func_02FD88(0, 1);
        func_02FF10();
    }
    D_00340074 = 0;
    D_00340030[12] = 0.115f;
    D_00340030[8] = D_0022CD40[8];
    D_00340030[9] = D_0022CD40[9];
    D_00340030[11] = D_0022CD40[11];
    D_00340030[1] = D_0022CD40[1];
    D_00340030[2] = D_0022CD40[2];
    D_00340030[3] = D_0022CD40[3];
    D_00340030[4] = D_0022CD40[4];
    D_00340030[6] = D_0022CD40[6];
    D_00340030[7] = D_0022CD40[7];
    D_00340030[15] = D_0022CD40[15];
    D_00340030[0] = 1.0f;
    D_00340030[10] = 1.0f;
    D_00340030[14] = z;
    D_00340030[13] = z;
    D_00340030[5] = 1.0f;
    memset(D_0033FFF0, 0, 0x40);
    D_0033FFF0[5] = 1.0f;
    D_0033FFF0[0] = 1.0f;
    D_0033FFF0[10] = 1.0f;
    func_0C3690();
    func_0C3EA0();
}
