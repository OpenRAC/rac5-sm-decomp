/* RAC5 role
 * Symbol: func_01B398
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02C910 opens the sound test menu, func_0C6548 pauses the
 *   audio, func_1447D8 starts a save operation and func_028290 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x01B398; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x01B398 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_0027EE68;
extern int D_00237F78;
extern int D_00237F80;
extern int D_00237F84;
extern unsigned char D_00237F9C;
extern int D_00237F94;
extern Q *D_0023CB2C;

extern void func_0C64C8(void);
extern void func_0C6548(int a);
extern void func_02C910(int a);
extern void func_01B970(void);
extern void func_028660(void);
extern int func_1447D8(int a);
extern void func_028290(void);
void func_01B398(void)
{
    int g;
    long f; int t;

    switch (D_0027EE68.state) {
    case 1:
        func_0C64C8();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02C910(D_00237F94);
        func_01B970();
        break;
    case 6:
        func_0C6548(D_0027EE68.f8);
        break;
    case 7:
        g = D_00237F78;
        D_00237F80 = 0;
        D_00237F84 = 5;
        if (g == -1)
            D_00237F78 = D_0027EE68.f8;
        f = 0;
        if (D_00237F78 != 0)
            { t = (D_00237F9C != 0); f = t; }
        if (f & 0xFF) {
            func_028660();
            func_1447D8(D_0023CB2C->f1C6C);
        }
        func_028290();
        func_028300();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_0027EE68.f8 = 0;
}
