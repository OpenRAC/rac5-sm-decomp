/* RAC5 role
 * Symbol: func_0C3E58
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_00208000 and calls func_019EA8 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00332528 from a table
 *   rectangle and calls func_0C4880.
 * Evidence: func_0A74F8 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_00207F8C. func_0AF820 fills the
 *   rectangle for table id 0x1EE and func_0AC4F8 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C3E58; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C3E58 */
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

extern unsigned char D_00208000;
extern int D_00207F90;
extern int D_00207F94;
extern int D_00207F80;
extern int D_00207F88;
extern int D_00207F8C;
extern int D_00207FF8;
extern int D_00207F68;
extern int D_00207F6C;
extern int D_00207F74;
extern int D_00207F78;
extern int D_00207F7C;
extern int D_0033257C;
extern Panel D_00332528;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_019EA8(int a, int b);
extern int func_0A74F8(int a);
extern int func_0AF820(int id, float f, Rect *r);
extern int func_0A9798(Rect *r);
extern int func_0A97C8(Rect *r);
extern int func_0A97F8(Rect *r);
extern int func_0A98B0(Rect *r);
extern void func_0AC4F8(Panel *p, short a, short b, short c, short d, int e);
extern void func_0C4880(void);

void func_0C3E58(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_00208000 = 1;
        func_019EA8(4, 0);
        return;
    }
    D_00207F90 = func_0A74F8(0);
    v = func_0A74F8(1);
    D_00207F94 = v;
    D_0033257C = 0;
    D_00207F68 = -1;
    D_00207F6C = 1;
    D_00207F88 = v;
    D_00207F8C = 0x20800;
    D_00207F74 = 0;
    D_00207F78 = 0;
    D_00207F7C = 0;
    D_00207F80 = -1;
    D_00207FF8 = 1;
    func_0AF820(0x1EE, 0.0f, &r);
    func_0AC4F8(&D_00332528, (short)func_0A9798(&r), (short)func_0A97C8(&r), (short)func_0A97F8(&r),
                (short)func_0A98B0(&r), 0x40602020);
    D_00332528.h10 = 0;
    D_00332528.h12 = 0;
    D_00332528.w20 |= 0x840;
    D_00332528.b39 = 0;
    func_0C4880();
}
