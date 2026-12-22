/* RAC5 role
 * Symbol: func_019FB8
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02AE50 opens the sound test menu, func_0B9C00 pauses the
 *   audio, func_12EC18 starts a save operation and func_026AA8 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x019FB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x019FB8 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_0021B8E8;
extern int D_001DE778;
extern int D_001DE780;
extern int D_001DE784;
extern unsigned char D_001DE79C;
extern int D_001DE794;
extern Q *D_001E332C;

extern void func_0B9B80(void);
extern void func_0B9C00(int a);
extern void func_02AE50(int a);
extern void func_01A590(void);
extern void func_026E78(void);
extern int func_12EC18(int a);
extern void func_026AA8(void);
void func_019FB8(void)
{
    int g;
    long f; int t;

    switch (D_0021B8E8.state) {
    case 1:
        func_0B9B80();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02AE50(D_001DE794);
        func_01A590();
        break;
    case 6:
        func_0B9C00(D_0021B8E8.f8);
        break;
    case 7:
        g = D_001DE778;
        D_001DE780 = 0;
        D_001DE784 = 5;
        if (g == -1)
            D_001DE778 = D_0021B8E8.f8;
        f = 0;
        if (D_001DE778 != 0)
            { t = (D_001DE79C != 0); f = t; }
        if (f & 0xFF) {
            func_026E78();
            func_12EC18(D_001E332C->f1C6C);
        }
        func_026AA8();
        func_026B18();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_0021B8E8.f8 = 0;
}
