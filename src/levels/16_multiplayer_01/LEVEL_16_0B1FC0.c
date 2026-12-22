/* RAC5 role
 * Symbol: func_0B1FC0
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001AD078 and calls func_018B98 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00277068 from a table
 *   rectangle and calls func_0B29E8.
 * Evidence: func_0956C0 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001AD004. func_09CDF8 fills the
 *   rectangle for table id 0x1EE and func_099AD0 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B1FC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B1FC0 */
typedef struct {
    int x;
    int y;
    int w;
    int h;
} Rect;

typedef struct {
    char pad00[0x10];
    short h10;
    short h12;
    char pad14[0x20 - 0x14];
    unsigned int w20;
    char pad24[0x39 - 0x24];
    unsigned char b39;
} Panel;

extern unsigned char D_001AD078;
extern int D_001AD008;
extern int D_001AD00C;
extern int D_001ACFF8;
extern int D_001AD000;
extern int D_001AD004;
extern int D_001AD070;
extern int D_001ACFE0;
extern int D_001ACFE4;
extern int D_001ACFEC;
extern int D_001ACFF0;
extern int D_001ACFF4;
extern int D_002770BC;
extern Panel D_00277068;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_018B98(int a, int b);
extern int func_0956C0(void);
extern int func_09CDF8(int id, float f, Rect *r);
extern int func_096D10(Rect *r);
extern int func_096D40(Rect *r);
extern int func_096D70(Rect *r);
extern int func_096E28(Rect *r);
extern void func_099AD0(Panel *p, short a, short b, short c, short d, int e);
extern void func_0B29E8(void);

void func_0B1FC0(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001AD078 = 1;
        func_018B98(4, 0);
        return;
    }
    D_001AD008 = ((int (*)(int a))func_0956C0)(0);
    v = ((int (*)(int a))func_0956C0)(1);
    D_001AD00C = v;
    D_002770BC = 0;
    D_001ACFE0 = -1;
    D_001ACFE4 = 1;
    D_001AD000 = v;
    D_001AD004 = 0x20800;
    D_001ACFEC = 0;
    D_001ACFF0 = 0;
    D_001ACFF4 = 0;
    D_001ACFF8 = -1;
    D_001AD070 = 1;
    func_09CDF8(0x1EE, 0.0f, &r);
    func_099AD0(&D_00277068, (short)func_096D10(&r), (short)func_096D40(&r), (short)func_096D70(&r),
                (short)func_096E28(&r), 0x40602020);
    D_00277068.h10 = 0;
    D_00277068.h12 = 0;
    D_00277068.w20 |= 0x840;
    D_00277068.b39 = 0;
    func_0B29E8();
}
