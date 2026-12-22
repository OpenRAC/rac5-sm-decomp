/* RAC5 role
 * Symbol: func_018A88
 * Name: RunPendingSceneRequest
 * Kind: descriptive
 * Subsystem: Multiplayer / Scene flow
 * Confidence: medium
 * Behavior: Runs the action for the pending request kind and then clears the
 *   request argument. Kind 1 resets a shared state block, kind 5 opens the
 *   menu chosen by D_0019C01C and clears that choice, kind 6 passes the
 *   argument to func_0A9F88. Kind 7 resets two flow values, takes the argument
 *   as slot when none is set, copies and loads the profile of the slot when a
 *   slot is set and D_0019C024 is nonzero, and applies the sound and screen
 *   settings.
 * Evidence: func_0257C8 copies item records into the profile D_001A2C34,
 *   func_025F98 loads settings from a profile slot, func_025530 sets the
 *   volumes and the output mode, and func_0255A0 sets the widescreen flag.
 *   Other functions compare the first word of D_001DEA68 with the numbers 1, 4
 *   and 6. The names of the request kinds are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x018A88; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x018A88 */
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

extern Request D_001DEA68;
extern int D_0019C000;
extern int D_0019C008;
extern int D_0019C00C;
extern int D_0019C01C;
extern unsigned char D_0019C024;
extern ProfileRef D_001A2C34;
extern LevelInfo *D_001E0228;

extern "C" {
extern void func_0A9F00(void);
extern void func_0A9F88(int argument);
extern void func_019120(void);
extern void func_029938(int menu);
extern void func_1102B8(unsigned char value);
extern void func_0257C8(void);
extern int func_025F98(int slot, char *data);
extern void func_025530(void);
extern void func_0255A0(void);

void func_018A88(void);
}

inline bool HasProfile()
{
    return D_0019C000 != 0 && D_0019C024;
}

void func_018A88(void)
{
    switch (D_001DEA68.kind) {
    case 1:
        func_0A9F00();
        break;
    case 5:
        func_029938(D_0019C01C);
        func_019120();
        break;
    case 6:
        func_0A9F88(D_001DEA68.argument);
        break;
    case 7:
        func_1102B8(0);
        D_0019C008 = 0;
        D_0019C00C = 5;
        if (D_0019C000 == -1)
            D_0019C000 = D_001DEA68.argument;
        if (HasProfile()) {
            func_0257C8();
            func_025F98(D_001E0228->slot, D_001A2C34.data);
        }
        func_025530();
        func_0255A0();
        break;
    case 10:
        break;
    }
    D_001DEA68.argument = 0;
}
