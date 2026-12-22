/* RAC5 role
 * Symbol: func_0ACA20
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0AB230 and func_0ABA40.
 * Evidence: func_09CD18 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_096CC0 reads one of them. D_0027E6F0 receives
 *   values from D_00175240 and D_0027E6B0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0ACA20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0ACA20 */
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

extern int D_0015BE4C;
extern int D_0015BE60;
extern float D_0015BE34;
extern int D_0015BE44;
extern Rec7 *D_0015BE48;
extern int D_0015BE40;
extern int D_0015BE5C;
extern int D_0015BE50;
extern int D_0015BE58;
extern int D_0015BE54;
extern int D_0015BE24;
extern int D_0015BE28;
extern Cfg *D_0015332C;
extern Ctx D_00186D40;
extern float D_00175240[16];
extern float D_0027E6F0[16];
extern int D_0027E734;
extern float D_0027E6B0[16];
extern int D_0027E690[4];
extern int D_0027E6A0[4];

extern void func_138908(void);
extern int func_09CD18(unsigned int id, int *out, float v);
extern int func_096CC0(char *record);
extern void func_02FF90(void *object, int enable);
extern int func_029970(int a, int b);
extern int func_029AF8(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0AB230(void);
extern void func_0ABA40(void);

void func_0ACA20(void)
{
    float z;

    D_0015BE4C = 0;
    D_0015BE60 = 0;
    func_138908();
    D_0015BE34 = 0.0f;
    z = D_0015BE34;
    D_0015BE24 = 2;
    D_0015BE28 = 2;
    D_0015BE5C = 0;
    D_0015BE50 = 0;
    D_0015BE58 = 0;
    D_0015BE54 = 0;
    func_09CD18(D_0015BE44 + 0x159, D_0027E690, z);
    func_09CD18((unsigned int)&D_0015BE48[D_0015BE44], D_0027E6A0, z);
    D_0015BE40 = func_096CC0((char *)D_0027E690);
    func_02FF90(&D_00186D40, 1);
    D_00186D40.flags &= ~((u64)1 << 50);
    D_00186D40.child->v74 = D_00186D40.v10C;
    if (D_0015332C->flag != 0) {
        func_029970(0, 1);
        func_029AF8();
    }
    D_0027E734 = 0;
    D_0027E6F0[12] = 0.115f;
    D_0027E6F0[8] = D_00175240[8];
    D_0027E6F0[9] = D_00175240[9];
    D_0027E6F0[11] = D_00175240[11];
    D_0027E6F0[1] = D_00175240[1];
    D_0027E6F0[2] = D_00175240[2];
    D_0027E6F0[3] = D_00175240[3];
    D_0027E6F0[4] = D_00175240[4];
    D_0027E6F0[6] = D_00175240[6];
    D_0027E6F0[7] = D_00175240[7];
    D_0027E6F0[15] = D_00175240[15];
    D_0027E6F0[0] = 1.0f;
    D_0027E6F0[10] = 1.0f;
    D_0027E6F0[14] = z;
    D_0027E6F0[13] = z;
    D_0027E6F0[5] = 1.0f;
    memset(D_0027E6B0, 0, 0x40);
    D_0027E6B0[5] = 1.0f;
    D_0027E6B0[0] = 1.0f;
    D_0027E6B0[10] = 1.0f;
    func_0AB230();
    func_0ABA40();
}
