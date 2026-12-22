/* RAC5 role
 * Symbol: func_0B1898
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001AE1F8 and calls func_018898 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_002771E8 from a table
 *   rectangle and calls func_0B22C0.
 * Evidence: func_094F50 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001AE184. func_09C688 fills the
 *   rectangle for table id 0x1EE and func_099360 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B1898; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B1898 */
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

extern unsigned char D_001AE1F8;
extern int D_001AE188;
extern int D_001AE18C;
extern int D_001AE178;
extern int D_001AE180;
extern int D_001AE184;
extern int D_001AE1F0;
extern int D_001AE160;
extern int D_001AE164;
extern int D_001AE16C;
extern int D_001AE170;
extern int D_001AE174;
extern int D_0027723C;
extern Panel D_002771E8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_018898(int a, int b);
extern int func_094F50(void);
extern int func_09C688(int id, float f, Rect *r);
extern int func_0965A0(Rect *r);
extern int func_0965D0(Rect *r);
extern int func_096600(Rect *r);
extern int func_0966B8(Rect *r);
extern void func_099360(Panel *p, short a, short b, short c, short d, int e);
extern void func_0B22C0(void);

void func_0B1898(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001AE1F8 = 1;
        func_018898(4, 0);
        return;
    }
    D_001AE188 = ((int (*)(int a))func_094F50)(0);
    v = ((int (*)(int a))func_094F50)(1);
    D_001AE18C = v;
    D_0027723C = 0;
    D_001AE160 = -1;
    D_001AE164 = 1;
    D_001AE180 = v;
    D_001AE184 = 0x20800;
    D_001AE16C = 0;
    D_001AE170 = 0;
    D_001AE174 = 0;
    D_001AE178 = -1;
    D_001AE1F0 = 1;
    func_09C688(0x1EE, 0.0f, &r);
    func_099360(&D_002771E8, (short)func_0965A0(&r), (short)func_0965D0(&r), (short)func_096600(&r),
                (short)func_0966B8(&r), 0x40602020);
    D_002771E8.h10 = 0;
    D_002771E8.h12 = 0;
    D_002771E8.w20 |= 0x840;
    D_002771E8.b39 = 0;
    func_0B22C0();
}
