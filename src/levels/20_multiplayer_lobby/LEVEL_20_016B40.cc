/* RAC5 role
 * Symbol: func_016B40
 * Name: RunPendingSceneRequest
 * Kind: descriptive
 * Subsystem: Multiplayer / Scene flow
 * Confidence: medium
 * Behavior: Runs the action for the pending request kind and then clears the
 *   request argument. Kind 1 resets a shared state block, kind 5 opens the
 *   menu chosen by D_000FD584 and clears that choice, kind 6 passes the
 *   argument to func_094BE0. Kind 7 resets two flow values, takes the argument
 *   as slot when none is set, copies and loads the profile of the slot when a
 *   slot is set and D_000FD58C is nonzero, and applies the sound and screen
 *   settings.
 * Evidence: func_022740 copies item records into the profile D_00104194,
 *   func_022EF8 loads settings from a profile slot, func_0224A8 sets the
 *   volumes and the output mode, and func_022518 sets the widescreen flag.
 *   Other functions compare the first word of D_00136268 with the numbers 1, 4
 *   and 6. The names of the request kinds are not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x016B40; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x016B40 */
typedef struct {
    int kind;
    int pad04;
    int argument;
} Request;

typedef struct {
    char pad00[0x174];
    int slot;
} LevelInfo;

typedef struct {
    char *data;
} ProfileRef;

extern Request D_00136268;
extern int D_000FD568;
extern int D_000FD570;
extern int D_000FD574;
extern int D_000FD584;
extern unsigned char D_000FD58C;
extern ProfileRef D_00104194;
extern LevelInfo *D_00137A28;

extern "C" {
extern void func_094B58(void);
extern void func_094BE0(int argument);
extern void func_0171D8(void);
extern void func_026698(int menu);
extern void func_0E2A00(unsigned char value);
extern void func_022740(void);
extern int func_022EF8(int slot, char *data);
extern void func_0224A8(void);
extern void func_022518(void);

void func_016B40(void);
}

inline bool HasProfile()
{
    return D_000FD568 != 0 && D_000FD58C;
}

void func_016B40(void)
{
    switch (D_00136268.kind) {
    case 1:
        func_094B58();
        break;
    case 5:
        func_026698(D_000FD584);
        func_0171D8();
        break;
    case 6:
        func_094BE0(D_00136268.argument);
        break;
    case 7:
        func_0E2A00(0);
        D_000FD570 = 0;
        D_000FD574 = 5;
        if (D_000FD568 == -1)
            D_000FD568 = D_00136268.argument;
        if (HasProfile()) {
            func_022740();
            func_022EF8(D_00137A28->slot, D_00104194.data);
        }
        func_0224A8();
        func_022518();
        break;
    case 10:
        break;
    }
    D_00136268.argument = 0;
}
