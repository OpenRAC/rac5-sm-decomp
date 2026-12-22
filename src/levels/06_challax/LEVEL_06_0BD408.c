/* RAC5 role
 * Symbol: func_0BD408
 * Name: OpenBufferedPanelScreen
 * Kind: inferred
 * Subsystem: HUD / Panel setup
 * Confidence: medium
 * Behavior: Tries to pause and synchronise the ATRAC streams. If the call
 *   returns zero it sets D_001EDF00 and calls func_019028 with 4 and 0.
 *   Otherwise it stores two work buffer addresses and their size, resets the
 *   related state words, initialises the panel D_00315EA8 from a table
 *   rectangle and calls func_0BDE30.
 * Evidence: func_0A0BB0 returns one of two buffer addresses 0x20800 bytes
 *   apart and the same value is stored in D_001EDE8C. func_0A8ED8 fills the
 *   rectangle for table id 0x1EE and func_0A5BB0 receives values derived from
 *   it. The meaning of the individual state words is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0BD408; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0BD408 */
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

extern unsigned char D_001EDF00;
extern int D_001EDE90;
extern int D_001EDE94;
extern int D_001EDE80;
extern int D_001EDE88;
extern int D_001EDE8C;
extern int D_001EDEF8;
extern int D_001EDE68;
extern int D_001EDE6C;
extern int D_001EDE74;
extern int D_001EDE78;
extern int D_001EDE7C;
extern int D_00315EFC;
extern Panel D_00315EA8;

extern int SND_PauseAndSyncATRAC__Fi(int a);
extern void func_019028(int a, int b);
extern int func_0A0BB0(int a);
extern int func_0A8ED8(int id, float f, Rect *r);
extern int func_0A2E50(Rect *r);
extern int func_0A2E80(Rect *r);
extern int func_0A2EB0(Rect *r);
extern int func_0A2F68(Rect *r);
extern void func_0A5BB0(Panel *p, short a, short b, short c, short d, int e);
extern void func_0BDE30(void);

void func_0BD408(void)
{
    Rect r;
    int v;

    if (SND_PauseAndSyncATRAC__Fi(-1) == 0) {
        D_001EDF00 = 1;
        func_019028(4, 0);
        return;
    }
    D_001EDE90 = func_0A0BB0(0);
    v = func_0A0BB0(1);
    D_001EDE94 = v;
    D_00315EFC = 0;
    D_001EDE68 = -1;
    D_001EDE6C = 1;
    D_001EDE88 = v;
    D_001EDE8C = 0x20800;
    D_001EDE74 = 0;
    D_001EDE78 = 0;
    D_001EDE7C = 0;
    D_001EDE80 = -1;
    D_001EDEF8 = 1;
    func_0A8ED8(0x1EE, 0.0f, &r);
    func_0A5BB0(&D_00315EA8, (short)func_0A2E50(&r), (short)func_0A2E80(&r), (short)func_0A2EB0(&r),
                (short)func_0A2F68(&r), 0x40602020);
    D_00315EA8.h10 = 0;
    D_00315EA8.h12 = 0;
    D_00315EA8.w20 |= 0x840;
    D_00315EA8.b39 = 0;
    func_0BDE30();
}
