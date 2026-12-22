/* RAC5 role
 * Symbol: func_016C08
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_025908 opens the sound test menu, func_09BCA0 pauses the
 *   audio, func_0F2168 starts a save operation and func_021C18 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x016C08, LEVEL_21.REL + 0x016C08; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x016C08 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_00177D68;
extern int D_00144060;
extern int D_00144068;
extern int D_0014406C;
extern unsigned char D_00144084;
extern int D_0014407C;
extern Q *D_00148C2C;

extern void func_09BC20(void);
extern void func_09BCA0(int a);
extern void func_025908(int a);
extern void func_0171E0(void);
extern void func_021F18(void);
extern int func_0F2168(int a);
extern void func_021C18(void);
void func_016C08(void)
{
    int g;
    long f; int t;

    switch (D_00177D68.state) {
    case 1:
        func_09BC20();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_025908(D_0014407C);
        func_0171E0();
        break;
    case 6:
        func_09BCA0(D_00177D68.f8);
        break;
    case 7:
        g = D_00144060;
        D_00144068 = 0;
        D_0014406C = 5;
        if (g == -1)
            D_00144060 = D_00177D68.f8;
        f = 0;
        if (D_00144060 != 0)
            { t = (D_00144084 != 0); f = t; }
        if (f & 0xFF) {
            func_021F18();
            func_0F2168(D_00148C2C->f1C6C);
        }
        func_021C18();
        func_021C88();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_00177D68.f8 = 0;
}
