/* RAC5 role
 * Symbol: func_0C9418
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_00213FC0 and calls func_01B188 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00340628 from a table
 *   rectangle and calls func_0C9E40.
 * Evidence: func_0ACCF0 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_00213F4C. func_0B5018 fills the
 *   rectangle for table id 0x1EE and func_0B1CF0 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C9418; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C9418 */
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

extern unsigned char D_00213FC0;
extern int D_00213F50;
extern int D_00213F54;
extern int D_00213F40;
extern int D_00213F48;
extern int D_00213F4C;
extern int D_00213FB8;
extern int D_00213F28;
extern int D_00213F2C;
extern int D_00213F34;
extern int D_00213F38;
extern int D_00213F3C;
extern int D_0034067C;
extern Panel D_00340628;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_01B188(int a, int b);
extern int func_0ACCF0(int a);
extern int func_0B5018(int id, float f, Rect *r);
extern int func_0AEF90(Rect *r);
extern int func_0AEFC0(Rect *r);
extern int func_0AEFF0(Rect *r);
extern int func_0AF0A8(Rect *r);
extern void func_0B1CF0(Panel *p, short a, short b, short c, short d, int e);
extern void func_0C9E40(void);

void func_0C9418(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_00213FC0 = 1;
        func_01B188(4, 0);
        return;
    }
    D_00213F50 = func_0ACCF0(0);
    v = func_0ACCF0(1);
    D_00213F54 = v;
    D_0034067C = 0;
    D_00213F28 = -1;
    D_00213F2C = 1;
    D_00213F48 = v;
    D_00213F4C = 0x20800;
    D_00213F34 = 0;
    D_00213F38 = 0;
    D_00213F3C = 0;
    D_00213F40 = -1;
    D_00213FB8 = 1;
    func_0B5018(0x1EE, 0.0f, &r);
    func_0B1CF0(&D_00340628, (short)func_0AEF90(&r), (short)func_0AEFC0(&r), (short)func_0AEFF0(&r),
                (short)func_0AF0A8(&r), 0x40602020);
    D_00340628.h10 = 0;
    D_00340628.h12 = 0;
    D_00340628.w20 |= 0x840;
    D_00340628.b39 = 0;
    func_0C9E40();
}
