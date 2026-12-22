/* RAC5 role
 * Symbol: func_09C4F0
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_0010F758 and calls func_016950 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_0019A8A8 from a table
 *   rectangle and calls func_09CF18.
 * Evidence: func_07FDB8 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_0010F6E4. func_0874F0 fills the
 *   rectangle for table id 0x1EE and func_0841C8 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x09C4F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x09C4F0 */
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

extern unsigned char D_0010F758;
extern int D_0010F6E8;
extern int D_0010F6EC;
extern int D_0010F6D8;
extern int D_0010F6E0;
extern int D_0010F6E4;
extern int D_0010F750;
extern int D_0010F6C0;
extern int D_0010F6C4;
extern int D_0010F6CC;
extern int D_0010F6D0;
extern int D_0010F6D4;
extern int D_0019A8FC;
extern Panel D_0019A8A8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_016950(int a, int b);
extern int func_07FDB8(void);
extern int func_0874F0(int id, float f, Rect *r);
extern int func_081408(Rect *r);
extern int func_081438(Rect *r);
extern int func_081468(Rect *r);
extern int func_081520(Rect *r);
extern void func_0841C8(Panel *p, short a, short b, short c, short d, int e);
extern void func_09CF18(void);

void func_09C4F0(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_0010F758 = 1;
        func_016950(4, 0);
        return;
    }
    D_0010F6E8 = ((int (*)(int a))func_07FDB8)(0);
    v = ((int (*)(int a))func_07FDB8)(1);
    D_0010F6EC = v;
    D_0019A8FC = 0;
    D_0010F6C0 = -1;
    D_0010F6C4 = 1;
    D_0010F6E0 = v;
    D_0010F6E4 = 0x20800;
    D_0010F6CC = 0;
    D_0010F6D0 = 0;
    D_0010F6D4 = 0;
    D_0010F6D8 = -1;
    D_0010F750 = 1;
    func_0874F0(0x1EE, 0.0f, &r);
    func_0841C8(&D_0019A8A8, (short)func_081408(&r), (short)func_081438(&r), (short)func_081468(&r),
                (short)func_081520(&r), 0x40602020);
    D_0019A8A8.h10 = 0;
    D_0019A8A8.h12 = 0;
    D_0019A8A8.w20 |= 0x840;
    D_0019A8A8.b39 = 0;
    func_09CF18();
}
