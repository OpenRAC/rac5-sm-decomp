/* RAC5 role
 * Symbol: func_018D88
 * Name: RunPendingSceneRequest
 * Kind: descriptive
 * Subsystem: Multiplayer / Scene flow
 * Confidence: medium
 * Behavior: Runs the action for the pending request kind and then clears the
 *   request argument. Kind 1 resets a shared state block, kind 5 opens the
 *   menu chosen by D_0019AE9C and clears that choice, kind 6 passes the
 *   argument to func_0AA6B0. Kind 7 resets two flow values, takes the argument
 *   as slot when none is set, copies and loads the profile of the slot when a
 *   slot is set and D_0019AEA4 is nonzero, and applies the sound and screen
 *   settings.
 * Evidence: func_025C20 copies item records into the profile D_001A1AB4,
 *   func_0263F0 loads settings from a profile slot, func_025988 sets the
 *   volumes and the output mode, and func_0259F8 sets the widescreen flag.
 *   Other functions compare the first word of D_001DE8E8 with the numbers 1, 4
 *   and 6. The names of the request kinds are not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x018D88; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x018D88 */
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

extern Request D_001DE8E8;
extern int D_0019AE80;
extern int D_0019AE88;
extern int D_0019AE8C;
extern int D_0019AE9C;
extern unsigned char D_0019AEA4;
extern ProfileRef D_001A1AB4;
extern LevelInfo *D_001E00A8;

extern "C" {
extern void func_0AA628(void);
extern void func_0AA6B0(int argument);
extern void func_019420(void);
extern void func_029B90(int menu);
extern void func_10FC18(unsigned char value);
extern void func_025C20(void);
extern int func_0263F0(int slot, char *data);
extern void func_025988(void);
extern void func_0259F8(void);

void func_018D88(void);
}

inline bool HasProfile()
{
    return D_0019AE80 != 0 && D_0019AEA4;
}

void func_018D88(void)
{
    switch (D_001DE8E8.kind) {
    case 1:
        func_0AA628();
        break;
    case 5:
        func_029B90(D_0019AE9C);
        func_019420();
        break;
    case 6:
        func_0AA6B0(D_001DE8E8.argument);
        break;
    case 7:
        func_10FC18(0);
        D_0019AE88 = 0;
        D_0019AE8C = 5;
        if (D_0019AE80 == -1)
            D_0019AE80 = D_001DE8E8.argument;
        if (HasProfile()) {
            func_025C20();
            func_0263F0(D_001E00A8->slot, D_001A1AB4.data);
        }
        func_025988();
        func_0259F8();
        break;
    case 10:
        break;
    }
    D_001DE8E8.argument = 0;
}
