/* RAC5 role
 * Symbol: func_0B98A8
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001D2400 and calls func_019338 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_002FA568 from a table
 *   rectangle and calls func_0BA2D0.
 * Evidence: func_09D150 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001D238C. func_0A5478 fills the
 *   rectangle for table id 0x1EE and func_0A2150 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B98A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B98A8 */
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

extern unsigned char D_001D2400;
extern int D_001D2390;
extern int D_001D2394;
extern int D_001D2380;
extern int D_001D2388;
extern int D_001D238C;
extern int D_001D23F8;
extern int D_001D2368;
extern int D_001D236C;
extern int D_001D2374;
extern int D_001D2378;
extern int D_001D237C;
extern int D_002FA5BC;
extern Panel D_002FA568;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_019338(int a, int b);
extern int func_09D150(int a);
extern int func_0A5478(int id, float f, Rect *r);
extern int func_09F3F0(Rect *r);
extern int func_09F420(Rect *r);
extern int func_09F450(Rect *r);
extern int func_09F508(Rect *r);
extern void func_0A2150(Panel *p, short a, short b, short c, short d, int e);
extern void func_0BA2D0(void);

void func_0B98A8(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001D2400 = 1;
        func_019338(4, 0);
        return;
    }
    D_001D2390 = func_09D150(0);
    v = func_09D150(1);
    D_001D2394 = v;
    D_002FA5BC = 0;
    D_001D2368 = -1;
    D_001D236C = 1;
    D_001D2388 = v;
    D_001D238C = 0x20800;
    D_001D2374 = 0;
    D_001D2378 = 0;
    D_001D237C = 0;
    D_001D2380 = -1;
    D_001D23F8 = 1;
    func_0A5478(0x1EE, 0.0f, &r);
    func_0A2150(&D_002FA568, (short)func_09F3F0(&r), (short)func_09F420(&r), (short)func_09F450(&r),
                (short)func_09F508(&r), 0x40602020);
    D_002FA568.h10 = 0;
    D_002FA568.h12 = 0;
    D_002FA568.w20 |= 0x840;
    D_002FA568.b39 = 0;
    func_0BA2D0();
}
