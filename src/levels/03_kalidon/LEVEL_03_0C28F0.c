/* RAC5 role
 * Symbol: func_0C28F0
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_00217680 and calls func_01A590 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00343FA8 from a table
 *   rectangle and calls func_0C3318.
 * Evidence: func_0A6160 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_0021760C. func_0AE488 fills the
 *   rectangle for table id 0x1EE and func_0AB160 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C28F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C28F0 */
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

extern unsigned char D_00217680;
extern int D_00217610;
extern int D_00217614;
extern int D_00217600;
extern int D_00217608;
extern int D_0021760C;
extern int D_00217678;
extern int D_002175E8;
extern int D_002175EC;
extern int D_002175F4;
extern int D_002175F8;
extern int D_002175FC;
extern int D_00343FFC;
extern Panel D_00343FA8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_01A590(int a, int b);
extern int func_0A6160(int a);
extern int func_0AE488(int id, float f, Rect *r);
extern int func_0A8400(Rect *r);
extern int func_0A8430(Rect *r);
extern int func_0A8460(Rect *r);
extern int func_0A8518(Rect *r);
extern void func_0AB160(Panel *p, short a, short b, short c, short d, int e);
extern void func_0C3318(void);

void func_0C28F0(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_00217680 = 1;
        func_01A590(4, 0);
        return;
    }
    D_00217610 = func_0A6160(0);
    v = func_0A6160(1);
    D_00217614 = v;
    D_00343FFC = 0;
    D_002175E8 = -1;
    D_002175EC = 1;
    D_00217608 = v;
    D_0021760C = 0x20800;
    D_002175F4 = 0;
    D_002175F8 = 0;
    D_002175FC = 0;
    D_00217600 = -1;
    D_00217678 = 1;
    func_0AE488(0x1EE, 0.0f, &r);
    func_0AB160(&D_00343FA8, (short)func_0A8400(&r), (short)func_0A8430(&r), (short)func_0A8460(&r),
                (short)func_0A8518(&r), 0x40602020);
    D_00343FA8.h10 = 0;
    D_00343FA8.h12 = 0;
    D_00343FA8.w20 |= 0x840;
    D_00343FA8.b39 = 0;
    func_0C3318();
}
