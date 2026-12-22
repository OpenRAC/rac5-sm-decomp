/* RAC5 role
 * Symbol: func_0B1500
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001A0678 and calls func_018518 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00268368 from a table
 *   rectangle and calls func_0B1F28.
 * Evidence: func_094BB8 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001A0604. func_09C2F0 fills the
 *   rectangle for table id 0x1EE and func_098FC8 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B1500; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B1500 */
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

extern unsigned char D_001A0678;
extern int D_001A0608;
extern int D_001A060C;
extern int D_001A05F8;
extern int D_001A0600;
extern int D_001A0604;
extern int D_001A0670;
extern int D_001A05E0;
extern int D_001A05E4;
extern int D_001A05EC;
extern int D_001A05F0;
extern int D_001A05F4;
extern int D_002683BC;
extern Panel D_00268368;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_018518(int a, int b);
extern int func_094BB8(void);
extern int func_09C2F0(int id, float f, Rect *r);
extern int func_096208(Rect *r);
extern int func_096238(Rect *r);
extern int func_096268(Rect *r);
extern int func_096320(Rect *r);
extern void func_098FC8(Panel *p, short a, short b, short c, short d, int e);
extern void func_0B1F28(void);

void func_0B1500(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001A0678 = 1;
        func_018518(4, 0);
        return;
    }
    D_001A0608 = ((int (*)(int a))func_094BB8)(0);
    v = ((int (*)(int a))func_094BB8)(1);
    D_001A060C = v;
    D_002683BC = 0;
    D_001A05E0 = -1;
    D_001A05E4 = 1;
    D_001A0600 = v;
    D_001A0604 = 0x20800;
    D_001A05EC = 0;
    D_001A05F0 = 0;
    D_001A05F4 = 0;
    D_001A05F8 = -1;
    D_001A0670 = 1;
    func_09C2F0(0x1EE, 0.0f, &r);
    func_098FC8(&D_00268368, (short)func_096208(&r), (short)func_096238(&r), (short)func_096268(&r),
                (short)func_096320(&r), 0x40602020);
    D_00268368.h10 = 0;
    D_00268368.h12 = 0;
    D_00268368.w20 |= 0x840;
    D_00268368.b39 = 0;
    func_0B1F28();
}
