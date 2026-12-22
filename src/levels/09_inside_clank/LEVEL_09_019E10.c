/* RAC5 role
 * Symbol: func_019E10
 * Name: RunPendingGameRequest
 * Kind: inferred
 * Subsystem: Game mode / Requests
 * Confidence: medium
 * Behavior: Carries out the pending request of the game state and clears its
 *   parameter. Request 1 resets the frontend state, 5 opens the sound test, 6
 *   pauses the game with the parameter and 7 leaves a level: it sets the next
 *   level when none is set, starts a save when saving is allowed and applies
 *   the audio and wide screen settings again.
 * Evidence: func_02AFF8 opens the sound test menu, func_0B8908 pauses the
 *   audio, func_12C238 starts a save operation and func_026C70 sets volume and
 *   output mode. The meaning of the request numbers is read from the called
 *   functions; requests 2 to 4 and 8 to 10 do nothing here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x019E10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x019E10 */
typedef struct {
    int state;
    int pad4;
    int f8;
} S;

typedef struct {
    char pad0[0x1C6C];
    int f1C6C;
} Q;

extern S D_00217368;
extern int D_001D91F8;
extern int D_001D9200;
extern int D_001D9204;
extern unsigned char D_001D921C;
extern int D_001D9214;
extern Q *D_001DDDAC;

extern void func_0B8888(void);
extern void func_0B8908(int a);
extern void func_02AFF8(int a);
extern void func_01A3E8(void);
extern void func_027040(void);
extern int func_12C238(int a);
extern void func_026C70(void);
void func_019E10(void)
{
    int g;
    long f; int t;

    switch (D_00217368.state) {
    case 1:
        func_0B8888();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_02AFF8(D_001D9214);
        func_01A3E8();
        break;
    case 6:
        func_0B8908(D_00217368.f8);
        break;
    case 7:
        g = D_001D91F8;
        D_001D9200 = 0;
        D_001D9204 = 5;
        if (g == -1)
            D_001D91F8 = D_00217368.f8;
        f = 0;
        if (D_001D91F8 != 0)
            { t = (D_001D921C != 0); f = t; }
        if (f & 0xFF) {
            func_027040();
            func_12C238(D_001DDDAC->f1C6C);
        }
        func_026C70();
        func_026CE0();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
    D_00217368.f8 = 0;
}
