/* RAC5 role
 * Symbol: func_01B380
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02C958 opens the sound test menu, func_0C1F68 pauses the
 *   audio, func_139650 starts a save operation and func_028450 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x01B380; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x01B380 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_002470E8;
extern int D_00204078;
extern int D_00204080;
extern int D_00204084;
extern unsigned char D_0020409C;
extern int D_00204094;
extern Q *D_00208C2C;

extern void func_0C1EE8(void);
extern void func_0C1F68(int a);
extern void func_02C958(int a);
extern void func_01B958(void);
extern void func_028820(void);
extern int func_139650(int a);
extern void func_028450(void);
void func_01B380(void)
{
    int g;
    long f; int t;

    switch (D_002470E8.state) {
    case 1:
        func_0C1EE8();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02C958(D_00204094);
        func_01B958();
        break;
    case 6:
        func_0C1F68(D_002470E8.f8);
        break;
    case 7:
        g = D_00204078;
        D_00204080 = 0;
        D_00204084 = 5;
        if (g == -1)
            D_00204078 = D_002470E8.f8;
        f = 0;
        if (D_00204078 != 0)
            { t = (D_0020409C != 0); f = t; }
        if (f & 0xFF) {
            func_028820();
            func_139650(D_00208C2C->f1C6C);
        }
        func_028450();
        func_0284C0();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_002470E8.f8 = 0;
}
