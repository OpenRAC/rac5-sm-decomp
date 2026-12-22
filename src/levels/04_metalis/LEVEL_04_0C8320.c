/* RAC5 role
 * Symbol: func_0C8320
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_002184C0 and calls func_01A4A8 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00343928 from a table
 *   rectangle and calls func_0C8D48.
 * Evidence: func_0AB5F0 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_0021844C. func_0B3958 fills the
 *   rectangle for table id 0x1EE and func_0B0630 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C8320; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C8320 */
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

extern unsigned char D_002184C0;
extern int D_00218450;
extern int D_00218454;
extern int D_00218440;
extern int D_00218448;
extern int D_0021844C;
extern int D_002184B8;
extern int D_00218428;
extern int D_0021842C;
extern int D_00218434;
extern int D_00218438;
extern int D_0021843C;
extern int D_0034397C;
extern Panel D_00343928;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_01A4A8(int a, int b);
extern int func_0AB5F0(int a);
extern int func_0B3958(int id, float f, Rect *r);
extern int func_0AD890(Rect *r);
extern int func_0AD8C0(Rect *r);
extern int func_0AD8F0(Rect *r);
extern int func_0AD9A8(Rect *r);
extern void func_0B0630(Panel *p, short a, short b, short c, short d, int e);
extern void func_0C8D48(void);

void func_0C8320(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_002184C0 = 1;
        func_01A4A8(4, 0);
        return;
    }
    D_00218450 = func_0AB5F0(0);
    v = func_0AB5F0(1);
    D_00218454 = v;
    D_0034397C = 0;
    D_00218428 = -1;
    D_0021842C = 1;
    D_00218448 = v;
    D_0021844C = 0x20800;
    D_00218434 = 0;
    D_00218438 = 0;
    D_0021843C = 0;
    D_00218440 = -1;
    D_002184B8 = 1;
    func_0B3958(0x1EE, 0.0f, &r);
    func_0B0630(&D_00343928, (short)func_0AD890(&r), (short)func_0AD8C0(&r), (short)func_0AD8F0(&r),
                (short)func_0AD9A8(&r), 0x40602020);
    D_00343928.h10 = 0;
    D_00343928.h12 = 0;
    D_00343928.w20 |= 0x840;
    D_00343928.b39 = 0;
    func_0C8D48();
}
