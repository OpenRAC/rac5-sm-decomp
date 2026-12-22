/* RAC5 role
 * Symbol: func_0B0F98
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001AE4F8 and calls func_0181E0 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_002773E8 from a table
 *   rectangle and calls func_0B19C0.
 * Evidence: func_0946D0 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001AE484. func_09BE08 fills the
 *   rectangle for table id 0x1EE and func_098AE0 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B0F98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B0F98 */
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

extern unsigned char D_001AE4F8;
extern int D_001AE488;
extern int D_001AE48C;
extern int D_001AE478;
extern int D_001AE480;
extern int D_001AE484;
extern int D_001AE4F0;
extern int D_001AE460;
extern int D_001AE464;
extern int D_001AE46C;
extern int D_001AE470;
extern int D_001AE474;
extern int D_0027743C;
extern Panel D_002773E8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_0181E0(int a, int b);
extern int func_0946D0(void);
extern int func_09BE08(int id, float f, Rect *r);
extern int func_095D20(Rect *r);
extern int func_095D50(Rect *r);
extern int func_095D80(Rect *r);
extern int func_095E38(Rect *r);
extern void func_098AE0(Panel *p, short a, short b, short c, short d, int e);
extern void func_0B19C0(void);

void func_0B0F98(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001AE4F8 = 1;
        func_0181E0(4, 0);
        return;
    }
    D_001AE488 = ((int (*)(int a))func_0946D0)(0);
    v = ((int (*)(int a))func_0946D0)(1);
    D_001AE48C = v;
    D_0027743C = 0;
    D_001AE460 = -1;
    D_001AE464 = 1;
    D_001AE480 = v;
    D_001AE484 = 0x20800;
    D_001AE46C = 0;
    D_001AE470 = 0;
    D_001AE474 = 0;
    D_001AE478 = -1;
    D_001AE4F0 = 1;
    func_09BE08(0x1EE, 0.0f, &r);
    func_098AE0(&D_002773E8, (short)func_095D20(&r), (short)func_095D50(&r), (short)func_095D80(&r),
                (short)func_095E38(&r), 0x40602020);
    D_002773E8.h10 = 0;
    D_002773E8.h12 = 0;
    D_002773E8.w20 |= 0x840;
    D_002773E8.b39 = 0;
    func_0B19C0();
}
