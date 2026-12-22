/* RAC5 role
 * Symbol: func_0C10B0
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001EE380 and calls func_019DC0 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00314FE8 from a table
 *   rectangle and calls func_0C1AD8.
 * Evidence: func_0A49A0 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001EE30C. func_0ACCC8 fills the
 *   rectangle for table id 0x1EE and func_0A99A0 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C10B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C10B0 */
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

extern unsigned char D_001EE380;
extern int D_001EE310;
extern int D_001EE314;
extern int D_001EE300;
extern int D_001EE308;
extern int D_001EE30C;
extern int D_001EE378;
extern int D_001EE2E8;
extern int D_001EE2EC;
extern int D_001EE2F4;
extern int D_001EE2F8;
extern int D_001EE2FC;
extern int D_0031503C;
extern Panel D_00314FE8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_019DC0(int a, int b);
extern int func_0A49A0(int a);
extern int func_0ACCC8(int id, float f, Rect *r);
extern int func_0A6C40(Rect *r);
extern int func_0A6C70(Rect *r);
extern int func_0A6CA0(Rect *r);
extern int func_0A6D58(Rect *r);
extern void func_0A99A0(Panel *p, short a, short b, short c, short d, int e);
extern void func_0C1AD8(void);

void func_0C10B0(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001EE380 = 1;
        func_019DC0(4, 0);
        return;
    }
    D_001EE310 = func_0A49A0(0);
    v = func_0A49A0(1);
    D_001EE314 = v;
    D_0031503C = 0;
    D_001EE2E8 = -1;
    D_001EE2EC = 1;
    D_001EE308 = v;
    D_001EE30C = 0x20800;
    D_001EE2F4 = 0;
    D_001EE2F8 = 0;
    D_001EE2FC = 0;
    D_001EE300 = -1;
    D_001EE378 = 1;
    func_0ACCC8(0x1EE, 0.0f, &r);
    func_0A99A0(&D_00314FE8, (short)func_0A6C40(&r), (short)func_0A6C70(&r), (short)func_0A6CA0(&r),
                (short)func_0A6D58(&r), 0x40602020);
    D_00314FE8.h10 = 0;
    D_00314FE8.h12 = 0;
    D_00314FE8.w20 |= 0x840;
    D_00314FE8.b39 = 0;
    func_0C1AD8();
}
