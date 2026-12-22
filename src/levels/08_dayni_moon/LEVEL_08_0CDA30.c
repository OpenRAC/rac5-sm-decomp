/* RAC5 role
 * Symbol: func_0CDA30
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_00247EC0 and calls func_01B1A0 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_003783A8 from a table
 *   rectangle and calls func_0CE458.
 * Evidence: func_0B0CD8 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_00247E4C. func_0B9040 fills the
 *   rectangle for table id 0x1EE and func_0B5D18 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0CDA30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0CDA30 */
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

extern unsigned char D_00247EC0;
extern int D_00247E50;
extern int D_00247E54;
extern int D_00247E40;
extern int D_00247E48;
extern int D_00247E4C;
extern int D_00247EB8;
extern int D_00247E28;
extern int D_00247E2C;
extern int D_00247E34;
extern int D_00247E38;
extern int D_00247E3C;
extern int D_003783FC;
extern Panel D_003783A8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_01B1A0(int a, int b);
extern int func_0B0CD8(int a);
extern int func_0B9040(int id, float f, Rect *r);
extern int func_0B2F78(Rect *r);
extern int func_0B2FA8(Rect *r);
extern int func_0B2FD8(Rect *r);
extern int func_0B3090(Rect *r);
extern void func_0B5D18(Panel *p, short a, short b, short c, short d, int e);
extern void func_0CE458(void);

void func_0CDA30(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_00247EC0 = 1;
        func_01B1A0(4, 0);
        return;
    }
    D_00247E50 = func_0B0CD8(0);
    v = func_0B0CD8(1);
    D_00247E54 = v;
    D_003783FC = 0;
    D_00247E28 = -1;
    D_00247E2C = 1;
    D_00247E48 = v;
    D_00247E4C = 0x20800;
    D_00247E34 = 0;
    D_00247E38 = 0;
    D_00247E3C = 0;
    D_00247E40 = -1;
    D_00247EB8 = 1;
    func_0B9040(0x1EE, 0.0f, &r);
    func_0B5D18(&D_003783A8, (short)func_0B2F78(&r), (short)func_0B2FA8(&r), (short)func_0B2FD8(&r),
                (short)func_0B3090(&r), 0x40602020);
    D_003783A8.h10 = 0;
    D_003783A8.h12 = 0;
    D_003783A8.w20 |= 0x840;
    D_003783A8.b39 = 0;
    func_0CE458();
}
