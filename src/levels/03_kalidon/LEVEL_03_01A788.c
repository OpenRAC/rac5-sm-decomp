/* RAC5 role
 * Symbol: func_01A788
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02BF88 opens the sound test menu, func_0BB440 pauses the
 *   audio, func_131668 starts a save operation and func_027B48 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x01A788; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x01A788 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_0024AA68;
extern int D_00207A78;
extern int D_00207A80;
extern int D_00207A84;
extern unsigned char D_00207A9C;
extern int D_00207A94;
extern Q *D_0020C62C;

extern void func_0BB3C0(void);
extern void func_0BB440(int a);
extern void func_02BF88(int a);
extern void func_01AD60(void);
extern void func_027F18(void);
extern int func_131668(int a);
extern void func_027B48(void);
void func_01A788(void)
{
    int g;
    long f; int t;

    switch (D_0024AA68.state) {
    case 1:
        func_0BB3C0();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02BF88(D_00207A94);
        func_01AD60();
        break;
    case 6:
        func_0BB440(D_0024AA68.f8);
        break;
    case 7:
        g = D_00207A78;
        D_00207A80 = 0;
        D_00207A84 = 5;
        if (g == -1)
            D_00207A78 = D_0024AA68.f8;
        f = 0;
        if (D_00207A78 != 0)
            { t = (D_00207A9C != 0); f = t; }
        if (f & 0xFF) {
            func_027F18();
            func_131668(D_0020C62C->f1C6C);
        }
        func_027B48();
        func_027BB8();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_0024AA68.f8 = 0;
}
