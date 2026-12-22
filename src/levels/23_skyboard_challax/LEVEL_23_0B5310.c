/* RAC5 role
 * Symbol: func_0B5310
 * Name: ResetOverlayView
 * Kind: descriptive
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears the overlay state words, sets its two mode words to 2,
 *   and looks up two layout rectangles for the current page. It enables the
 *   main object, clears one of its flag bits, copies its selection value into
 *   the attached record, and runs a pending request when the level lock byte
 *   is set. It then builds the view matrix from a template and a second
 *   identity-like matrix, and calls func_0B3B20 and func_0B4330.
 * Evidence: func_0A5478 decodes a table entry into four outputs that callers
 *   use as a rectangle, and func_09F420 reads one of them. D_002F9F70 receives
 *   values from D_001EAF40 and D_002F9F30 is cleared by memset before its
 *   diagonal is set. The purpose of the cleared flag bit is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B5310; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B5310 */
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

extern int D_001CFECC;
extern int D_001CFEE0;
extern float D_001CFEB4;
extern int D_001CFEC4;
extern Rec7 *D_001CFEC8;
extern int D_001CFEC0;
extern int D_001CFEDC;
extern int D_001CFED0;
extern int D_001CFED8;
extern int D_001CFED4;
extern int D_001CFEA4;
extern int D_001CFEA8;
extern Cfg *D_001C73AC;
extern Ctx D_002025C0;
extern float D_001EAF40[16];
extern float D_002F9F70[16];
extern int D_002F9FB4;
extern float D_002F9F30[16];
extern int D_002F9F10[4];
extern int D_002F9F20[4];

extern void func_19C818(void);
extern int func_0A5478(unsigned int id, int *out, float v);
extern int func_09F420(char *record);
extern void func_033570(void *object, int enable);
extern int func_02CF50(int a, int b);
extern int func_02D0D8(void);
extern void *memset(void *p, int c, unsigned int n);
extern int func_0B3B20(void);
extern void func_0B4330(void);

void func_0B5310(void)
{
    float z;

    D_001CFECC = 0;
    D_001CFEE0 = 0;
    func_19C818();
    D_001CFEB4 = 0.0f;
    z = D_001CFEB4;
    D_001CFEA4 = 2;
    D_001CFEA8 = 2;
    D_001CFEDC = 0;
    D_001CFED0 = 0;
    D_001CFED8 = 0;
    D_001CFED4 = 0;
    func_0A5478(D_001CFEC4 + 0x159, D_002F9F10, z);
    func_0A5478((unsigned int)&D_001CFEC8[D_001CFEC4], D_002F9F20, z);
    D_001CFEC0 = func_09F420((char *)D_002F9F10);
    func_033570(&D_002025C0, 1);
    D_002025C0.flags &= ~((u64)1 << 50);
    D_002025C0.child->v74 = D_002025C0.v10C;
    if (D_001C73AC->flag != 0) {
        func_02CF50(0, 1);
        func_02D0D8();
    }
    D_002F9FB4 = 0;
    D_002F9F70[12] = 0.115f;
    D_002F9F70[8] = D_001EAF40[8];
    D_002F9F70[9] = D_001EAF40[9];
    D_002F9F70[11] = D_001EAF40[11];
    D_002F9F70[1] = D_001EAF40[1];
    D_002F9F70[2] = D_001EAF40[2];
    D_002F9F70[3] = D_001EAF40[3];
    D_002F9F70[4] = D_001EAF40[4];
    D_002F9F70[6] = D_001EAF40[6];
    D_002F9F70[7] = D_001EAF40[7];
    D_002F9F70[15] = D_001EAF40[15];
    D_002F9F70[0] = 1.0f;
    D_002F9F70[10] = 1.0f;
    D_002F9F70[14] = z;
    D_002F9F70[13] = z;
    D_002F9F70[5] = 1.0f;
    memset(D_002F9F30, 0, 0x40);
    D_002F9F30[5] = 1.0f;
    D_002F9F30[0] = 1.0f;
    D_002F9F30[10] = 1.0f;
    func_0B3B20();
    func_0B4330();
}
