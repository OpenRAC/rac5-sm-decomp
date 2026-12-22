/* RAC5 role
 * Symbol: func_01B0E0
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02C4D0 opens the sound test menu, func_0BD6B8 pauses the
 *   audio, func_1362A0 starts a save operation and func_027FC8 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x01B0E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x01B0E0 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_002454E8;
extern int D_002036F8;
extern int D_00203700;
extern int D_00203704;
extern unsigned char D_0020371C;
extern int D_00203714;
extern Q *D_002082AC;

extern void func_0BD638(void);
extern void func_0BD6B8(int a);
extern void func_02C4D0(int a);
extern void func_01B6B8(void);
extern void func_028398(void);
extern int func_1362A0(int a);
extern void func_027FC8(void);
void func_01B0E0(void)
{
    int g;
    long f; int t;

    switch (D_002454E8.state) {
    case 1:
        func_0BD638();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02C4D0(D_00203714);
        func_01B6B8();
        break;
    case 6:
        func_0BD6B8(D_002454E8.f8);
        break;
    case 7:
        g = D_002036F8;
        D_00203700 = 0;
        D_00203704 = 5;
        if (g == -1)
            D_002036F8 = D_002454E8.f8;
        f = 0;
        if (D_002036F8 != 0)
            { t = (D_0020371C != 0); f = t; }
        if (f & 0xFF) {
            func_028398();
            func_1362A0(D_002082AC->f1C6C);
        }
        func_027FC8();
        func_028038();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_002454E8.f8 = 0;
}
