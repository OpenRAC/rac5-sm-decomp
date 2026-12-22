/* RAC5 role
 * Symbol: func_018708
 * Name: RunPendingSceneRequest
 * Kind: descriptive
 * Subsystem: Multiplayer / Scene flow
 * Confidence: medium
 * Behavior: Runs the action for the pending request kind and then clears the
 *   request argument. Kind 1 resets a shared state block, kind 5 opens the
 *   menu chosen by D_0018E49C and clears that choice, kind 6 passes the
 *   argument to func_0A9BF0. Kind 7 resets two flow values, takes the argument
 *   as slot when none is set, copies and loads the profile of the slot when a
 *   slot is set and D_0018E4A4 is nonzero, and applies the sound and screen
 *   settings.
 * Evidence: func_0255A0 copies item records into the profile D_001950B4,
 *   func_025D70 loads settings from a profile slot, func_025308 sets the
 *   volumes and the output mode, and func_025378 sets the widescreen flag.
 *   Other functions compare the first word of D_001CFBE8 with the numbers 1, 4
 *   and 6. The names of the request kinds are not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x018708; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x018708 */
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

extern Request D_001CFBE8;
extern int D_0018E480;
extern int D_0018E488;
extern int D_0018E48C;
extern int D_0018E49C;
extern unsigned char D_0018E4A4;
extern ProfileRef D_001950B4;
extern LevelInfo *D_001D13A8;

extern "C" {
extern void func_0A9B68(void);
extern void func_0A9BF0(int argument);
extern void func_018DA0(void);
extern void func_029510(int menu);
extern void func_10F190(unsigned char value);
extern void func_0255A0(void);
extern int func_025D70(int slot, char *data);
extern void func_025308(void);
extern void func_025378(void);

void func_018708(void);
}

inline bool HasProfile()
{
    return D_0018E480 != 0 && D_0018E4A4;
}

void func_018708(void)
{
    switch (D_001CFBE8.kind) {
    case 1:
        func_0A9B68();
        break;
    case 5:
        func_029510(D_0018E49C);
        func_018DA0();
        break;
    case 6:
        func_0A9BF0(D_001CFBE8.argument);
        break;
    case 7:
        func_10F190(0);
        D_0018E488 = 0;
        D_0018E48C = 5;
        if (D_0018E480 == -1)
            D_0018E480 = D_001CFBE8.argument;
        if (HasProfile()) {
            func_0255A0();
            func_025D70(D_001D13A8->slot, D_001950B4.data);
        }
        func_025308();
        func_025378();
        break;
    case 10:
        break;
    }
    D_001CFBE8.argument = 0;
}
