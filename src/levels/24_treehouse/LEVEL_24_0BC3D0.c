/* RAC5 role
 * Symbol: func_0BC3D0
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001CFC80 and calls func_018E18 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_002F4FE8 from a table
 *   rectangle and calls func_0BCDF8.
 * Evidence: func_09FC58 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001CFC0C. func_0A7F80 fills the
 *   rectangle for table id 0x1EE and func_0A4C58 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0BC3D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0BC3D0 */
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

extern unsigned char D_001CFC80;
extern int D_001CFC10;
extern int D_001CFC14;
extern int D_001CFC00;
extern int D_001CFC08;
extern int D_001CFC0C;
extern int D_001CFC78;
extern int D_001CFBE8;
extern int D_001CFBEC;
extern int D_001CFBF4;
extern int D_001CFBF8;
extern int D_001CFBFC;
extern int D_002F503C;
extern Panel D_002F4FE8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_018E18(int a, int b);
extern int func_09FC58(int a);
extern int func_0A7F80(int id, float f, Rect *r);
extern int func_0A1EF8(Rect *r);
extern int func_0A1F28(Rect *r);
extern int func_0A1F58(Rect *r);
extern int func_0A2010(Rect *r);
extern void func_0A4C58(Panel *p, short a, short b, short c, short d, int e);
extern void func_0BCDF8(void);

void func_0BC3D0(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001CFC80 = 1;
        func_018E18(4, 0);
        return;
    }
    D_001CFC10 = func_09FC58(0);
    v = func_09FC58(1);
    D_001CFC14 = v;
    D_002F503C = 0;
    D_001CFBE8 = -1;
    D_001CFBEC = 1;
    D_001CFC08 = v;
    D_001CFC0C = 0x20800;
    D_001CFBF4 = 0;
    D_001CFBF8 = 0;
    D_001CFBFC = 0;
    D_001CFC00 = -1;
    D_001CFC78 = 1;
    func_0A7F80(0x1EE, 0.0f, &r);
    func_0A4C58(&D_002F4FE8, (short)func_0A1EF8(&r), (short)func_0A1F28(&r), (short)func_0A1F58(&r),
                (short)func_0A2010(&r), 0x40602020);
    D_002F4FE8.h10 = 0;
    D_002F4FE8.h12 = 0;
    D_002F4FE8.w20 |= 0x840;
    D_002F4FE8.b39 = 0;
    func_0BCDF8();
}
