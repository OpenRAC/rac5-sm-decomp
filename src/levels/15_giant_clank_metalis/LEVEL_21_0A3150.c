/* RAC5 role
 * Symbol: func_0A3150
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_00153C80 and calls func_016A10 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00240968 from a table
 *   rectangle and calls func_0A3B78.
 * Evidence: func_086CA8 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_00153C0C. func_08EFD0 fills the
 *   rectangle for table id 0x1EE and func_08BCA8 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0A3150; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0A3150 */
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

extern unsigned char D_00153C80;
extern int D_00153C10;
extern int D_00153C14;
extern int D_00153C00;
extern int D_00153C08;
extern int D_00153C0C;
extern int D_00153C78;
extern int D_00153BE8;
extern int D_00153BEC;
extern int D_00153BF4;
extern int D_00153BF8;
extern int D_00153BFC;
extern int D_002409BC;
extern Panel D_00240968;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_016A10(int a, int b);
extern int func_086CA8(int a);
extern int func_08EFD0(int id, float f, Rect *r);
extern int func_088F48(Rect *r);
extern int func_088F78(Rect *r);
extern int func_088FA8(Rect *r);
extern int func_089060(Rect *r);
extern void func_08BCA8(Panel *p, short a, short b, short c, short d, int e);
extern void func_0A3B78(void);

void func_0A3150(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_00153C80 = 1;
        func_016A10(4, 0);
        return;
    }
    D_00153C10 = func_086CA8(0);
    v = func_086CA8(1);
    D_00153C14 = v;
    D_002409BC = 0;
    D_00153BE8 = -1;
    D_00153BEC = 1;
    D_00153C08 = v;
    D_00153C0C = 0x20800;
    D_00153BF4 = 0;
    D_00153BF8 = 0;
    D_00153BFC = 0;
    D_00153C00 = -1;
    D_00153C78 = 1;
    func_08EFD0(0x1EE, 0.0f, &r);
    func_08BCA8(&D_00240968, (short)func_088F48(&r), (short)func_088F78(&r), (short)func_088FA8(&r),
                (short)func_089060(&r), 0x40602020);
    D_00240968.h10 = 0;
    D_00240968.h12 = 0;
    D_00240968.w20 |= 0x840;
    D_00240968.b39 = 0;
    func_0A3B78();
}
