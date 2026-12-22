/* RAC5 role
 * Symbol: func_017038
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_026728 opens the sound test menu, func_0A9B00 pauses the
 *   audio, func_10A770 starts a save operation and func_0225F8 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x017038; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x017038 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_001817E8;
extern int D_0014E778;
extern int D_0014E780;
extern int D_0014E784;
extern unsigned char D_0014E79C;
extern int D_0014E794;
extern Q *D_0015332C;

extern void func_0A9A80(void);
extern void func_0A9B00(int a);
extern void func_026728(int a);
extern void func_017610(void);
extern void func_0228F8(void);
extern int func_10A770(int a);
extern void func_0225F8(void);
void func_017038(void)
{
    int g;
    long f; int t;

    switch (D_001817E8.state) {
    case 1:
        func_0A9A80();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_026728(D_0014E794);
        func_017610();
        break;
    case 6:
        func_0A9B00(D_001817E8.f8);
        break;
    case 7:
        g = D_0014E778;
        D_0014E780 = 0;
        D_0014E784 = 5;
        if (g == -1)
            D_0014E778 = D_001817E8.f8;
        f = 0;
        if (D_0014E778 != 0)
            { t = (D_0014E79C != 0); f = t; }
        if (f & 0xFF) {
            func_0228F8();
            func_10A770(D_0015332C->f1C6C);
        }
        func_0225F8();
        func_022668();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_001817E8.f8 = 0;
}
