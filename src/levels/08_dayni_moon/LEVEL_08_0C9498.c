/* RAC5 role
 * Symbol: func_0C9498
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0C7CA8 and func_0C84B8.
 * Evidence: func_0B9040 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0B2FA8 reads one of them. D_00377DB0 receives
 *   values from D_00261A40 and D_00377D70 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C9498; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C9498 */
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

extern int D_0024598C;
extern int D_002459A0;
extern float D_00245974;
extern int D_00245984;
extern Rec7 *D_00245988;
extern int D_00245980;
extern int D_0024599C;
extern int D_00245990;
extern int D_00245998;
extern int D_00245994;
extern int D_00245964;
extern int D_00245968;
extern Cfg *D_0023CB2C;
extern Ctx D_002843D0;
extern float D_00261A40[16];
extern float D_00377DB0[16];
extern int D_00377DF4;
extern float D_00377D70[16];
extern int D_00377D50[4];
extern int D_00377D60[4];

extern void func_1FE7D8(void);
extern int func_0B9040(unsigned int id, int *out, float v);
extern int func_0B2FA8(char *record);
extern void func_03F110(void *object, int enable);
extern int func_02FD40(int a, int b);
extern int func_02FEC8(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0C7CA8(void);
extern void func_0C84B8(void);

void func_0C9498(void)
{
    float z;

    D_0024598C = 0;
    D_002459A0 = 0;
    func_1FE7D8();
    D_00245974 = 0.0f;
    z = D_00245974;
    D_00245964 = 2;
    D_00245968 = 2;
    D_0024599C = 0;
    D_00245990 = 0;
    D_00245998 = 0;
    D_00245994 = 0;
    func_0B9040(D_00245984 + 0x159, D_00377D50, z);
    func_0B9040((unsigned int)&D_00245988[D_00245984], D_00377D60, z);
    D_00245980 = func_0B2FA8((char *)D_00377D50);
    func_03F110(&D_002843D0, 1);
    D_002843D0.flags &= ~((u64)1 << 50);
    D_002843D0.child->v74 = D_002843D0.v10C;
    if (D_0023CB2C->flag != 0) {
        func_02FD40(0, 1);
        func_02FEC8();
    }
    D_00377DF4 = 0;
    D_00377DB0[12] = 0.115f;
    D_00377DB0[8] = D_00261A40[8];
    D_00377DB0[9] = D_00261A40[9];
    D_00377DB0[11] = D_00261A40[11];
    D_00377DB0[1] = D_00261A40[1];
    D_00377DB0[2] = D_00261A40[2];
    D_00377DB0[3] = D_00261A40[3];
    D_00377DB0[4] = D_00261A40[4];
    D_00377DB0[6] = D_00261A40[6];
    D_00377DB0[7] = D_00261A40[7];
    D_00377DB0[15] = D_00261A40[15];
    D_00377DB0[0] = 1.0f;
    D_00377DB0[10] = 1.0f;
    D_00377DB0[14] = z;
    D_00377DB0[13] = z;
    D_00377DB0[5] = 1.0f;
    memset(D_00377D70, 0, 0x40);
    D_00377D70[5] = 1.0f;
    D_00377D70[0] = 1.0f;
    D_00377D70[10] = 1.0f;
    func_0C7CA8();
    func_0C84B8();
}
