/* RAC5 role
 * Symbol: func_0C05D0
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0BEDE0 and func_0BF5F0.
 * Evidence: func_0B0708 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0AA6B0 reads one of them. D_0033E430 receives
 *   values from D_0022CAC0 and D_0033E3F0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C05D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C05D0 */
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

extern int D_00210DCC;
extern int D_00210DE0;
extern float D_00210DB4;
extern int D_00210DC4;
extern Rec7 *D_00210DC8;
extern int D_00210DC0;
extern int D_00210DDC;
extern int D_00210DD0;
extern int D_00210DD8;
extern int D_00210DD4;
extern int D_00210DA4;
extern int D_00210DA8;
extern Cfg *D_002082AC;
extern Ctx D_0024AA40;
extern float D_0022CAC0[16];
extern float D_0033E430[16];
extern int D_0033E474;
extern float D_0033E3F0[16];
extern int D_0033E3D0[4];
extern int D_0033E3E0[4];

extern void func_1D2E48(void);
extern int func_0B0708(unsigned int id, int *out, float v);
extern int func_0AA6B0(char *record);
extern void func_03A570(void *object, int enable);
extern int func_02F900(int a, int b);
extern int func_02FA88(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0BEDE0(void);
extern void func_0BF5F0(void);

void func_0C05D0(void)
{
    float z;

    D_00210DCC = 0;
    D_00210DE0 = 0;
    func_1D2E48();
    D_00210DB4 = 0.0f;
    z = D_00210DB4;
    D_00210DA4 = 2;
    D_00210DA8 = 2;
    D_00210DDC = 0;
    D_00210DD0 = 0;
    D_00210DD8 = 0;
    D_00210DD4 = 0;
    func_0B0708(D_00210DC4 + 0x159, D_0033E3D0, z);
    func_0B0708((unsigned int)&D_00210DC8[D_00210DC4], D_0033E3E0, z);
    D_00210DC0 = func_0AA6B0((char *)D_0033E3D0);
    func_03A570(&D_0024AA40, 1);
    D_0024AA40.flags &= ~((u64)1 << 50);
    D_0024AA40.child->v74 = D_0024AA40.v10C;
    if (D_002082AC->flag != 0) {
        func_02F900(0, 1);
        func_02FA88();
    }
    D_0033E474 = 0;
    D_0033E430[12] = 0.115f;
    D_0033E430[8] = D_0022CAC0[8];
    D_0033E430[9] = D_0022CAC0[9];
    D_0033E430[11] = D_0022CAC0[11];
    D_0033E430[1] = D_0022CAC0[1];
    D_0033E430[2] = D_0022CAC0[2];
    D_0033E430[3] = D_0022CAC0[3];
    D_0033E430[4] = D_0022CAC0[4];
    D_0033E430[6] = D_0022CAC0[6];
    D_0033E430[7] = D_0022CAC0[7];
    D_0033E430[15] = D_0022CAC0[15];
    D_0033E430[0] = 1.0f;
    D_0033E430[10] = 1.0f;
    D_0033E430[14] = z;
    D_0033E430[13] = z;
    D_0033E430[5] = 1.0f;
    memset(D_0033E3F0, 0, 0x40);
    D_0033E3F0[5] = 1.0f;
    D_0033E3F0[0] = 1.0f;
    D_0033E3F0[10] = 1.0f;
    func_0BEDE0();
    func_0BF5F0();
}
