/* RAC5 role
 * Symbol: func_019010
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_0296D8 opens the sound test menu, func_0B4EE8 pauses the
 *   audio, func_128DA0 starts a save operation and func_025598 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x019010; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x019010 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_001FBAE8;
extern int D_001C0078;
extern int D_001C0080;
extern int D_001C0084;
extern unsigned char D_001C009C;
extern int D_001C0094;
extern Q *D_001C4C2C;

extern void func_0B4E68(void);
extern void func_0B4EE8(int a);
extern void func_0296D8(int a);
extern void func_0195E8(void);
extern void func_025898(void);
extern int func_128DA0(int a);
extern void func_025598(void);
void func_019010(void)
{
    int g;
    long f; int t;

    switch (D_001FBAE8.state) {
    case 1:
        func_0B4E68();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_0296D8(D_001C0094);
        func_0195E8();
        break;
    case 6:
        func_0B4EE8(D_001FBAE8.f8);
        break;
    case 7:
        g = D_001C0078;
        D_001C0080 = 0;
        D_001C0084 = 5;
        if (g == -1)
            D_001C0078 = D_001FBAE8.f8;
        f = 0;
        if (D_001C0078 != 0)
            { t = (D_001C009C != 0); f = t; }
        if (f & 0xFF) {
            func_025898();
            func_128DA0(D_001C4C2C->f1C6C);
        }
        func_025598();
        func_025608();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_001FBAE8.f8 = 0;
}
