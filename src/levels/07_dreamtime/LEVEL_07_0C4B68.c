/* RAC5 role
 * Symbol: func_0C4B68
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_00213300 and calls func_01AEE8 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_0033EA28 from a table
 *   rectangle and calls func_0C5590.
 * Evidence: func_0A83E0 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_0021328C. func_0B0708 fills the
 *   rectangle for table id 0x1EE and func_0AD3E0 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C4B68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C4B68 */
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

extern unsigned char D_00213300;
extern int D_00213290;
extern int D_00213294;
extern int D_00213280;
extern int D_00213288;
extern int D_0021328C;
extern int D_002132F8;
extern int D_00213268;
extern int D_0021326C;
extern int D_00213274;
extern int D_00213278;
extern int D_0021327C;
extern int D_0033EA7C;
extern Panel D_0033EA28;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_01AEE8(int a, int b);
extern int func_0A83E0(int a);
extern int func_0B0708(int id, float f, Rect *r);
extern int func_0AA680(Rect *r);
extern int func_0AA6B0(Rect *r);
extern int func_0AA6E0(Rect *r);
extern int func_0AA798(Rect *r);
extern void func_0AD3E0(Panel *p, short a, short b, short c, short d, int e);
extern void func_0C5590(void);

void func_0C4B68(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_00213300 = 1;
        func_01AEE8(4, 0);
        return;
    }
    D_00213290 = func_0A83E0(0);
    v = func_0A83E0(1);
    D_00213294 = v;
    D_0033EA7C = 0;
    D_00213268 = -1;
    D_0021326C = 1;
    D_00213288 = v;
    D_0021328C = 0x20800;
    D_00213274 = 0;
    D_00213278 = 0;
    D_0021327C = 0;
    D_00213280 = -1;
    D_002132F8 = 1;
    func_0B0708(0x1EE, 0.0f, &r);
    func_0AD3E0(&D_0033EA28, (short)func_0AA680(&r), (short)func_0AA6B0(&r), (short)func_0AA6E0(&r),
                (short)func_0AA798(&r), 0x40602020);
    D_0033EA28.h10 = 0;
    D_0033EA28.h12 = 0;
    D_0033EA28.w20 |= 0x840;
    D_0033EA28.b39 = 0;
    func_0C5590();
}
