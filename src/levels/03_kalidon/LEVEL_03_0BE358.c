/* RAC5 role
 * Symbol: func_0BE358
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0BCB68 and func_0BD378.
 * Evidence: func_0AE488 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0A8430 reads one of them. D_003439B0 receives
 *   values from D_00230CC0 and D_00343970 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0BE358; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0BE358 */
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

extern int D_0021514C;
extern int D_00215160;
extern float D_00215134;
extern int D_00215144;
extern Rec7 *D_00215148;
extern int D_00215140;
extern int D_0021515C;
extern int D_00215150;
extern int D_00215158;
extern int D_00215154;
extern int D_00215124;
extern int D_00215128;
extern Cfg *D_0020C62C;
extern Ctx D_0024FFC0;
extern float D_00230CC0[16];
extern float D_003439B0[16];
extern int D_003439F4;
extern float D_00343970[16];
extern int D_00343950[4];
extern int D_00343960[4];

extern void func_1D77F8(void);
extern int func_0AE488(unsigned int id, int *out, float v);
extern int func_0A8430(char *record);
extern void func_038280(void *object, int enable);
extern int func_02F3B8(int a, int b);
extern int func_02F540(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0BCB68(void);
extern void func_0BD378(void);

void func_0BE358(void)
{
    float z;

    D_0021514C = 0;
    D_00215160 = 0;
    func_1D77F8();
    D_00215134 = 0.0f;
    z = D_00215134;
    D_00215124 = 2;
    D_00215128 = 2;
    D_0021515C = 0;
    D_00215150 = 0;
    D_00215158 = 0;
    D_00215154 = 0;
    func_0AE488(D_00215144 + 0x159, D_00343950, z);
    func_0AE488((unsigned int)&D_00215148[D_00215144], D_00343960, z);
    D_00215140 = func_0A8430((char *)D_00343950);
    func_038280(&D_0024FFC0, 1);
    D_0024FFC0.flags &= ~((u64)1 << 50);
    D_0024FFC0.child->v74 = D_0024FFC0.v10C;
    if (D_0020C62C->flag != 0) {
        func_02F3B8(0, 1);
        func_02F540();
    }
    D_003439F4 = 0;
    D_003439B0[12] = 0.115f;
    D_003439B0[8] = D_00230CC0[8];
    D_003439B0[9] = D_00230CC0[9];
    D_003439B0[11] = D_00230CC0[11];
    D_003439B0[1] = D_00230CC0[1];
    D_003439B0[2] = D_00230CC0[2];
    D_003439B0[3] = D_00230CC0[3];
    D_003439B0[4] = D_00230CC0[4];
    D_003439B0[6] = D_00230CC0[6];
    D_003439B0[7] = D_00230CC0[7];
    D_003439B0[15] = D_00230CC0[15];
    D_003439B0[0] = 1.0f;
    D_003439B0[10] = 1.0f;
    D_003439B0[14] = z;
    D_003439B0[13] = z;
    D_003439B0[5] = 1.0f;
    memset(D_00343970, 0, 0x40);
    D_00343970[5] = 1.0f;
    D_00343970[0] = 1.0f;
    D_00343970[10] = 1.0f;
    func_0BCB68();
    func_0BD378();
}
