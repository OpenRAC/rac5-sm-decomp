/* RAC5 role
 * Symbol: func_0B0FB8
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_0015E380 and calls func_016E40 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_0027ECE8 from a table
 *   rectangle and calls func_0B19E0.
 * Evidence: func_0949F0 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_0015E30C. func_09CD18 fills the
 *   rectangle for table id 0x1EE and func_0999F0 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B0FB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B0FB8 */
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

extern unsigned char D_0015E380;
extern int D_0015E310;
extern int D_0015E314;
extern int D_0015E300;
extern int D_0015E308;
extern int D_0015E30C;
extern int D_0015E378;
extern int D_0015E2E8;
extern int D_0015E2EC;
extern int D_0015E2F4;
extern int D_0015E2F8;
extern int D_0015E2FC;
extern int D_0027ED3C;
extern Panel D_0027ECE8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_016E40(int a, int b);
extern int func_0949F0(int a);
extern int func_09CD18(int id, float f, Rect *r);
extern int func_096C90(Rect *r);
extern int func_096CC0(Rect *r);
extern int func_096CF0(Rect *r);
extern int func_096DA8(Rect *r);
extern void func_0999F0(Panel *p, short a, short b, short c, short d, int e);
extern void func_0B19E0(void);

void func_0B0FB8(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_0015E380 = 1;
        func_016E40(4, 0);
        return;
    }
    D_0015E310 = func_0949F0(0);
    v = func_0949F0(1);
    D_0015E314 = v;
    D_0027ED3C = 0;
    D_0015E2E8 = -1;
    D_0015E2EC = 1;
    D_0015E308 = v;
    D_0015E30C = 0x20800;
    D_0015E2F4 = 0;
    D_0015E2F8 = 0;
    D_0015E2FC = 0;
    D_0015E300 = -1;
    D_0015E378 = 1;
    func_09CD18(0x1EE, 0.0f, &r);
    func_0999F0(&D_0027ECE8, (short)func_096C90(&r), (short)func_096CC0(&r), (short)func_096CF0(&r),
                (short)func_096DA8(&r), 0x40602020);
    D_0027ECE8.h10 = 0;
    D_0027ECE8.h12 = 0;
    D_0027ECE8.w20 |= 0x840;
    D_0027ECE8.b39 = 0;
    func_0B19E0();
}
