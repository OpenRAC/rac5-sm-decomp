/* RAC5 role
 * Symbol: func_0B8E70
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0B7680 and func_0B7E90.
 * Evidence: func_0A8ED8 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0A2E80 reads one of them. D_003158B0 receives
 *   values from D_00206C40 and D_00315870 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B8E70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B8E70 */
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

extern int D_001EB9CC;
extern int D_001EB9E0;
extern float D_001EB9B4;
extern int D_001EB9C4;
extern Rec7 *D_001EB9C8;
extern int D_001EB9C0;
extern int D_001EB9DC;
extern int D_001EB9D0;
extern int D_001EB9D8;
extern int D_001EB9D4;
extern int D_001EB9A4;
extern int D_001EB9A8;
extern Cfg *D_001E2EAC;
extern Ctx D_00221EC0;
extern float D_00206C40[16];
extern float D_003158B0[16];
extern int D_003158F4;
extern float D_00315870[16];
extern int D_00315850[4];
extern int D_00315860[4];

extern void func_1B3888(void);
extern int func_0A8ED8(unsigned int id, int *out, float v);
extern int func_0A2E80(char *record);
extern void func_036A90(void *object, int enable);
extern int func_02D9A8(int a, int b);
extern int func_02DB30(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0B7680(void);
extern void func_0B7E90(void);

void func_0B8E70(void)
{
    float z;

    D_001EB9CC = 0;
    D_001EB9E0 = 0;
    func_1B3888();
    D_001EB9B4 = 0.0f;
    z = D_001EB9B4;
    D_001EB9A4 = 2;
    D_001EB9A8 = 2;
    D_001EB9DC = 0;
    D_001EB9D0 = 0;
    D_001EB9D8 = 0;
    D_001EB9D4 = 0;
    func_0A8ED8(D_001EB9C4 + 0x159, D_00315850, z);
    func_0A8ED8((unsigned int)&D_001EB9C8[D_001EB9C4], D_00315860, z);
    D_001EB9C0 = func_0A2E80((char *)D_00315850);
    func_036A90(&D_00221EC0, 1);
    D_00221EC0.flags &= ~((u64)1 << 50);
    D_00221EC0.child->v74 = D_00221EC0.v10C;
    if (D_001E2EAC->flag != 0) {
        func_02D9A8(0, 1);
        func_02DB30();
    }
    D_003158F4 = 0;
    D_003158B0[12] = 0.115f;
    D_003158B0[8] = D_00206C40[8];
    D_003158B0[9] = D_00206C40[9];
    D_003158B0[11] = D_00206C40[11];
    D_003158B0[1] = D_00206C40[1];
    D_003158B0[2] = D_00206C40[2];
    D_003158B0[3] = D_00206C40[3];
    D_003158B0[4] = D_00206C40[4];
    D_003158B0[6] = D_00206C40[6];
    D_003158B0[7] = D_00206C40[7];
    D_003158B0[15] = D_00206C40[15];
    D_003158B0[0] = 1.0f;
    D_003158B0[10] = 1.0f;
    D_003158B0[14] = z;
    D_003158B0[13] = z;
    D_003158B0[5] = 1.0f;
    memset(D_00315870, 0, 0x40);
    D_00315870[5] = 1.0f;
    D_00315870[0] = 1.0f;
    D_00315870[10] = 1.0f;
    func_0B7680();
    func_0B7E90();
}
