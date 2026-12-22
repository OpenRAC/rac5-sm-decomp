/* RAC5 role
 * Symbol: func_019530
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_029D08 opens the sound test menu, func_0B23F0 pauses the
 *   audio, func_124A18 starts a save operation and func_0259C0 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x019530; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x019530 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_001FD068;
extern int D_001C27F8;
extern int D_001C2800;
extern int D_001C2804;
extern unsigned char D_001C281C;
extern int D_001C2814;
extern Q *D_001C73AC;

extern void func_0B2370(void);
extern void func_0B23F0(int a);
extern void func_029D08(int a);
extern void func_019B08(void);
extern void func_025D90(void);
extern int func_124A18(int a);
extern void func_0259C0(void);
void func_019530(void)
{
    int g;
    long f; int t;

    switch (D_001FD068.state) {
    case 1:
        func_0B2370();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_029D08(D_001C2814);
        func_019B08();
        break;
    case 6:
        func_0B23F0(D_001FD068.f8);
        break;
    case 7:
        g = D_001C27F8;
        D_001C2800 = 0;
        D_001C2804 = 5;
        if (g == -1)
            D_001C27F8 = D_001FD068.f8;
        f = 0;
        if (D_001C27F8 != 0)
            { t = (D_001C281C != 0); f = t; }
        if (f & 0xFF) {
            func_025D90();
            func_124A18(D_001C73AC->f1C6C);
        }
        func_0259C0();
        func_025A30();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_001FD068.f8 = 0;
}
