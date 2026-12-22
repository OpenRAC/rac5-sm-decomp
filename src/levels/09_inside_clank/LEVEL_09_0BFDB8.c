/* RAC5 role
 * Symbol: func_0BFDB8
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001E8E00 and calls func_019C18 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_003108A8 from a table
 *   rectangle and calls func_0C07E0.
 * Evidence: func_0A3690 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001E8D8C. func_0AB9B8 fills the
 *   rectangle for table id 0x1EE and func_0A8690 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BFDB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BFDB8 */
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

extern unsigned char D_001E8E00;
extern int D_001E8D90;
extern int D_001E8D94;
extern int D_001E8D80;
extern int D_001E8D88;
extern int D_001E8D8C;
extern int D_001E8DF8;
extern int D_001E8D68;
extern int D_001E8D6C;
extern int D_001E8D74;
extern int D_001E8D78;
extern int D_001E8D7C;
extern int D_003108FC;
extern Panel D_003108A8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_019C18(int a, int b);
extern int func_0A3690(int a);
extern int func_0AB9B8(int id, float f, Rect *r);
extern int func_0A5930(Rect *r);
extern int func_0A5960(Rect *r);
extern int func_0A5990(Rect *r);
extern int func_0A5A48(Rect *r);
extern void func_0A8690(Panel *p, short a, short b, short c, short d, int e);
extern void func_0C07E0(void);

void func_0BFDB8(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001E8E00 = 1;
        func_019C18(4, 0);
        return;
    }
    D_001E8D90 = func_0A3690(0);
    v = func_0A3690(1);
    D_001E8D94 = v;
    D_003108FC = 0;
    D_001E8D68 = -1;
    D_001E8D6C = 1;
    D_001E8D88 = v;
    D_001E8D8C = 0x20800;
    D_001E8D74 = 0;
    D_001E8D78 = 0;
    D_001E8D7C = 0;
    D_001E8D80 = -1;
    D_001E8DF8 = 1;
    func_0AB9B8(0x1EE, 0.0f, &r);
    func_0A8690(&D_003108A8, (short)func_0A5930(&r), (short)func_0A5960(&r), (short)func_0A5990(&r),
                (short)func_0A5A48(&r), 0x40602020);
    D_003108A8.h10 = 0;
    D_003108A8.h12 = 0;
    D_003108A8.w20 |= 0x840;
    D_003108A8.b39 = 0;
    func_0C07E0();
}
