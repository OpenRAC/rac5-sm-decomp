/* RAC5 role
 * Symbol: func_01A0A0
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02C020 opens the sound test menu, func_0BC9A0 pauses the
 *   audio, func_131120 starts a save operation and func_027548 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x01A0A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x01A0A0 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_00238FE8;
extern int D_001F83F8;
extern int D_001F8400;
extern int D_001F8404;
extern unsigned char D_001F841C;
extern int D_001F8414;
extern Q *D_001FCFAC;

extern void func_0BC920(void);
extern void func_0BC9A0(int a);
extern void func_02C020(int a);
extern void func_01A678(void);
extern void func_027918(void);
extern int func_131120(int a);
extern void func_027548(void);
void func_01A0A0(void)
{
    int g;
    long f; int t;

    switch (D_00238FE8.state) {
    case 1:
        func_0BC920();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02C020(D_001F8414);
        func_01A678();
        break;
    case 6:
        func_0BC9A0(D_00238FE8.f8);
        break;
    case 7:
        g = D_001F83F8;
        D_001F8400 = 0;
        D_001F8404 = 5;
        if (g == -1)
            D_001F83F8 = D_00238FE8.f8;
        f = 0;
        if (D_001F83F8 != 0)
            { t = (D_001F841C != 0); f = t; }
        if (f & 0xFF) {
            func_027918();
            func_131120(D_001FCFAC->f1C6C);
        }
        func_027548();
        func_0275B8();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_00238FE8.f8 = 0;
}
