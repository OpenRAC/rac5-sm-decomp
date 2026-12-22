/* RAC5 role
 * Symbol: func_01A6A0
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02BE38 opens the sound test menu, func_0C0E38 pauses the
 *   audio, func_13F720 starts a save operation and func_0278F8 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x01A6A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x01A6A0 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_0024A3E8;
extern int D_00208578;
extern int D_00208580;
extern int D_00208584;
extern unsigned char D_0020859C;
extern int D_00208594;
extern Q *D_0020D12C;

extern void func_0C0DB8(void);
extern void func_0C0E38(int a);
extern void func_02BE38(int a);
extern void func_01AC78(void);
extern void func_027CC8(void);
extern int func_13F720(int a);
extern void func_0278F8(void);
void func_01A6A0(void)
{
    int g;
    long f; int t;

    switch (D_0024A3E8.state) {
    case 1:
        func_0C0DB8();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02BE38(D_00208594);
        func_01AC78();
        break;
    case 6:
        func_0C0E38(D_0024A3E8.f8);
        break;
    case 7:
        g = D_00208578;
        D_00208580 = 0;
        D_00208584 = 5;
        if (g == -1)
            D_00208578 = D_0024A3E8.f8;
        f = 0;
        if (D_00208578 != 0)
            { t = (D_0020859C != 0); f = t; }
        if (f & 0xFF) {
            func_027CC8();
            func_13F720(D_0020D12C->f1C6C);
        }
        func_0278F8();
        func_027968();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_0024A3E8.f8 = 0;
}
