/* RAC5 role
 * Symbol: func_0AD2D8
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0ABAE8 and func_0AC2F8.
 * Evidence: func_09C688 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0965D0 reads one of them. D_00276BF0 receives
 *   values from D_001CDE80 and D_00276BB0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0AD2D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0AD2D8 */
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

extern int D_001ABCCC;
extern int D_001ABCE0;
extern float D_001ABCB4;
extern int D_001ABCC4;
extern Rec7 *D_001ABCC8;
extern int D_001ABCC0;
extern int D_001ABCDC;
extern int D_001ABCD0;
extern int D_001ABCD8;
extern int D_001ABCD4;
extern int D_001ABCA4;
extern int D_001ABCA8;
extern Cfg *D_001A2C34;
extern Ctx D_001E4210;
extern float D_001CDE80[16];
extern float D_00276BF0[16];
extern int D_00276C34;
extern float D_00276BB0[16];
extern int D_00276B90[4];
extern int D_00276BA0[4];

extern void func_17C578(void);
extern int func_09C688(unsigned int id, int *out, float v);
extern int func_0965D0(char *record);
extern void func_035740(void *object, int enable);
extern int func_02CB80(int a, int b);
extern int func_02CD08(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0ABAE8(void);
extern void func_0AC2F8(void);

void func_0AD2D8(void)
{
    float z;

    D_001ABCCC = 0;
    D_001ABCE0 = 0;
    func_17C578();
    D_001ABCB4 = 0.0f;
    z = D_001ABCB4;
    D_001ABCA4 = 2;
    D_001ABCA8 = 2;
    D_001ABCDC = 0;
    D_001ABCD0 = 0;
    D_001ABCD8 = 0;
    D_001ABCD4 = 0;
    func_09C688(D_001ABCC4 + 0x159, D_00276B90, z);
    func_09C688((unsigned int)&D_001ABCC8[D_001ABCC4], D_00276BA0, z);
    D_001ABCC0 = func_0965D0((char *)D_00276B90);
    func_035740(&D_001E4210, 1);
    D_001E4210.flags &= ~((u64)1 << 50);
    D_001E4210.child->v74 = D_001E4210.v10C;
    if (D_001A2C34->flag != 0) {
        func_02CB80(0, 1);
        func_02CD08();
    }
    D_00276C34 = 0;
    D_00276BF0[12] = 0.115f;
    D_00276BF0[8] = D_001CDE80[8];
    D_00276BF0[9] = D_001CDE80[9];
    D_00276BF0[11] = D_001CDE80[11];
    D_00276BF0[1] = D_001CDE80[1];
    D_00276BF0[2] = D_001CDE80[2];
    D_00276BF0[3] = D_001CDE80[3];
    D_00276BF0[4] = D_001CDE80[4];
    D_00276BF0[6] = D_001CDE80[6];
    D_00276BF0[7] = D_001CDE80[7];
    D_00276BF0[15] = D_001CDE80[15];
    D_00276BF0[0] = 1.0f;
    D_00276BF0[10] = 1.0f;
    D_00276BF0[14] = z;
    D_00276BF0[13] = z;
    D_00276BF0[5] = 1.0f;
    memset(D_00276BB0, 0, 0x40);
    D_00276BB0[5] = 1.0f;
    D_00276BB0[0] = 1.0f;
    D_00276BB0[10] = 1.0f;
    func_0ABAE8();
    func_0AC2F8();
}
