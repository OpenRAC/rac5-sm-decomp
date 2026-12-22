/* RAC5 role
 * Symbol: func_0C3D88
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0C2598 and func_0C2DA8.
 * Evidence: func_0B3958 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_0AD8C0 reads one of them. D_00343330 receives
 *   values from D_00231740 and D_003432F0 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C3D88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C3D88 */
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

extern int D_00215F8C;
extern int D_00215FA0;
extern float D_00215F74;
extern int D_00215F84;
extern Rec7 *D_00215F88;
extern int D_00215F80;
extern int D_00215F9C;
extern int D_00215F90;
extern int D_00215F98;
extern int D_00215F94;
extern int D_00215F64;
extern int D_00215F68;
extern Cfg *D_0020D12C;
extern Ctx D_0024F950;
extern float D_00231740[16];
extern float D_00343330[16];
extern int D_00343374;
extern float D_003432F0[16];
extern int D_003432D0[4];
extern int D_003432E0[4];

extern void func_1D9858(void);
extern int func_0B3958(unsigned int id, int *out, float v);
extern int func_0AD8C0(char *record);
extern void func_03B688(void *object, int enable);
extern int func_02F268(int a, int b);
extern int func_02F3F0(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0C2598(void);
extern void func_0C2DA8(void);

void func_0C3D88(void)
{
    float z;

    D_00215F8C = 0;
    D_00215FA0 = 0;
    func_1D9858();
    D_00215F74 = 0.0f;
    z = D_00215F74;
    D_00215F64 = 2;
    D_00215F68 = 2;
    D_00215F9C = 0;
    D_00215F90 = 0;
    D_00215F98 = 0;
    D_00215F94 = 0;
    func_0B3958(D_00215F84 + 0x159, D_003432D0, z);
    func_0B3958((unsigned int)&D_00215F88[D_00215F84], D_003432E0, z);
    D_00215F80 = func_0AD8C0((char *)D_003432D0);
    func_03B688(&D_0024F950, 1);
    D_0024F950.flags &= ~((u64)1 << 50);
    D_0024F950.child->v74 = D_0024F950.v10C;
    if (D_0020D12C->flag != 0) {
        func_02F268(0, 1);
        func_02F3F0();
    }
    D_00343374 = 0;
    D_00343330[12] = 0.115f;
    D_00343330[8] = D_00231740[8];
    D_00343330[9] = D_00231740[9];
    D_00343330[11] = D_00231740[11];
    D_00343330[1] = D_00231740[1];
    D_00343330[2] = D_00231740[2];
    D_00343330[3] = D_00231740[3];
    D_00343330[4] = D_00231740[4];
    D_00343330[6] = D_00231740[6];
    D_00343330[7] = D_00231740[7];
    D_00343330[15] = D_00231740[15];
    D_00343330[0] = 1.0f;
    D_00343330[10] = 1.0f;
    D_00343330[14] = z;
    D_00343330[13] = z;
    D_00343330[5] = 1.0f;
    memset(D_003432F0, 0, 0x40);
    D_003432F0[5] = 1.0f;
    D_003432F0[0] = 1.0f;
    D_003432F0[10] = 1.0f;
    func_0C2598();
    func_0C2DA8();
}
