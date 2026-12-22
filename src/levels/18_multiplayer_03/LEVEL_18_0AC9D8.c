/* RAC5 role
 * Symbol: func_0AC9D8
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0AB1E8 and func_0AB9F8.
 * Evidence: func_09BE08 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_095D50 reads one of them. D_00276DF0 receives
 *   values from D_001CE200 and D_00276DB0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0AC9D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0AC9D8 */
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

extern int D_001ABFCC;
extern int D_001ABFE0;
extern float D_001ABFB4;
extern int D_001ABFC4;
extern Rec7 *D_001ABFC8;
extern int D_001ABFC0;
extern int D_001ABFDC;
extern int D_001ABFD0;
extern int D_001ABFD8;
extern int D_001ABFD4;
extern int D_001ABFA4;
extern int D_001ABFA8;
extern Cfg *D_001A2F34;
extern Ctx D_001E4410;
extern float D_001CE200[16];
extern float D_00276DF0[16];
extern int D_00276E34;
extern float D_00276DB0[16];
extern int D_00276D90[4];
extern int D_00276DA0[4];

extern void func_17FF18(void);
extern int func_09BE08(unsigned int id, int *out, float v);
extern int func_095D50(char *record);
extern void func_034C80(void *object, int enable);
extern int func_02C388(int a, int b);
extern int func_02C510(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0AB1E8(void);
extern void func_0AB9F8(void);

void func_0AC9D8(void)
{
    float z;

    D_001ABFCC = 0;
    D_001ABFE0 = 0;
    func_17FF18();
    D_001ABFB4 = 0.0f;
    z = D_001ABFB4;
    D_001ABFA4 = 2;
    D_001ABFA8 = 2;
    D_001ABFDC = 0;
    D_001ABFD0 = 0;
    D_001ABFD8 = 0;
    D_001ABFD4 = 0;
    func_09BE08(D_001ABFC4 + 0x159, D_00276D90, z);
    func_09BE08((unsigned int)&D_001ABFC8[D_001ABFC4], D_00276DA0, z);
    D_001ABFC0 = func_095D50((char *)D_00276D90);
    func_034C80(&D_001E4410, 1);
    D_001E4410.flags &= ~((u64)1 << 50);
    D_001E4410.child->v74 = D_001E4410.v10C;
    if (D_001A2F34->flag != 0) {
        func_02C388(0, 1);
        func_02C510();
    }
    D_00276E34 = 0;
    D_00276DF0[12] = 0.115f;
    D_00276DF0[8] = D_001CE200[8];
    D_00276DF0[9] = D_001CE200[9];
    D_00276DF0[11] = D_001CE200[11];
    D_00276DF0[1] = D_001CE200[1];
    D_00276DF0[2] = D_001CE200[2];
    D_00276DF0[3] = D_001CE200[3];
    D_00276DF0[4] = D_001CE200[4];
    D_00276DF0[6] = D_001CE200[6];
    D_00276DF0[7] = D_001CE200[7];
    D_00276DF0[15] = D_001CE200[15];
    D_00276DF0[0] = 1.0f;
    D_00276DF0[10] = 1.0f;
    D_00276DF0[14] = z;
    D_00276DF0[13] = z;
    D_00276DF0[5] = 1.0f;
    memset(D_00276DB0, 0, 0x40);
    D_00276DB0[5] = 1.0f;
    D_00276DB0[0] = 1.0f;
    D_00276DB0[10] = 1.0f;
    func_0AB1E8();
    func_0AB9F8();
}
