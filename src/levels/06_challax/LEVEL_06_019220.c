/* RAC5 role
 * Symbol: func_019220
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02A578 opens the sound test menu, func_0B5F58 pauses the
 *   audio, func_129970 starts a save operation and func_026218 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x019220; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x019220 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_0021C968;
extern int D_001DE2F8;
extern int D_001DE300;
extern int D_001DE304;
extern unsigned char D_001DE31C;
extern int D_001DE314;
extern Q *D_001E2EAC;

extern void func_0B5ED8(void);
extern void func_0B5F58(int a);
extern void func_02A578(int a);
extern void func_0197F8(void);
extern void func_0265E8(void);
extern int func_129970(int a);
extern void func_026218(void);
void func_019220(void)
{
    int g;
    long f; int t;

    switch (D_0021C968.state) {
    case 1:
        func_0B5ED8();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02A578(D_001DE314);
        func_0197F8();
        break;
    case 6:
        func_0B5F58(D_0021C968.f8);
        break;
    case 7:
        g = D_001DE2F8;
        D_001DE300 = 0;
        D_001DE304 = 5;
        if (g == -1)
            D_001DE2F8 = D_0021C968.f8;
        f = 0;
        if (D_001DE2F8 != 0)
            { t = (D_001DE31C != 0); f = t; }
        if (f & 0xFF) {
            func_0265E8();
            func_129970(D_001E2EAC->f1C6C);
        }
        func_026218();
        func_026288();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_0021C968.f8 = 0;
}
