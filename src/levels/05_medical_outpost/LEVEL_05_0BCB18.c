/* RAC5 role
 * Symbol: func_0BCB18
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0BB328 and func_0BBB38.
 * Evidence: func_0ACCC8 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0A6C70 reads one of them. D_003149F0 receives
 *   values from D_00206CC0 and D_003149B0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0BCB18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0BCB18 */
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

extern int D_001EBE4C;
extern int D_001EBE60;
extern float D_001EBE34;
extern int D_001EBE44;
extern Rec7 *D_001EBE48;
extern int D_001EBE40;
extern int D_001EBE5C;
extern int D_001EBE50;
extern int D_001EBE58;
extern int D_001EBE54;
extern int D_001EBE24;
extern int D_001EBE28;
extern Cfg *D_001E332C;
extern Ctx D_00220E40;
extern float D_00206CC0[16];
extern float D_003149F0[16];
extern int D_00314A34;
extern float D_003149B0[16];
extern int D_00314990[4];
extern int D_003149A0[4];

extern void func_1B6810(void);
extern int func_0ACCC8(unsigned int id, int *out, float v);
extern int func_0A6C70(char *record);
extern void func_037D50(void *object, int enable);
extern int func_02E280(int a, int b);
extern int func_02E408(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0BB328(void);
extern void func_0BBB38(void);

void func_0BCB18(void)
{
    float z;

    D_001EBE4C = 0;
    D_001EBE60 = 0;
    func_1B6810();
    D_001EBE34 = 0.0f;
    z = D_001EBE34;
    D_001EBE24 = 2;
    D_001EBE28 = 2;
    D_001EBE5C = 0;
    D_001EBE50 = 0;
    D_001EBE58 = 0;
    D_001EBE54 = 0;
    func_0ACCC8(D_001EBE44 + 0x159, D_00314990, z);
    func_0ACCC8((unsigned int)&D_001EBE48[D_001EBE44], D_003149A0, z);
    D_001EBE40 = func_0A6C70((char *)D_00314990);
    func_037D50(&D_00220E40, 1);
    D_00220E40.flags &= ~((u64)1 << 50);
    D_00220E40.child->v74 = D_00220E40.v10C;
    if (D_001E332C->flag != 0) {
        func_02E280(0, 1);
        func_02E408();
    }
    D_00314A34 = 0;
    D_003149F0[12] = 0.115f;
    D_003149F0[8] = D_00206CC0[8];
    D_003149F0[9] = D_00206CC0[9];
    D_003149F0[11] = D_00206CC0[11];
    D_003149F0[1] = D_00206CC0[1];
    D_003149F0[2] = D_00206CC0[2];
    D_003149F0[3] = D_00206CC0[3];
    D_003149F0[4] = D_00206CC0[4];
    D_003149F0[6] = D_00206CC0[6];
    D_003149F0[7] = D_00206CC0[7];
    D_003149F0[15] = D_00206CC0[15];
    D_003149F0[0] = 1.0f;
    D_003149F0[10] = 1.0f;
    D_003149F0[14] = z;
    D_003149F0[13] = z;
    D_003149F0[5] = 1.0f;
    memset(D_003149B0, 0, 0x40);
    D_003149B0[5] = 1.0f;
    D_003149B0[0] = 1.0f;
    D_003149B0[10] = 1.0f;
    func_0BB328();
    func_0BBB38();
}
