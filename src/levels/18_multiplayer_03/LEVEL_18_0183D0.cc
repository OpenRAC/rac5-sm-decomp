/* RAC5 role
 * Symbol: func_0183D0
 * Name: RunPendingSceneRequest
 * Kind: descriptive
 * Subsystem: Multiplayer / Scene flow
 * Confidence: medium
 * Behavior: Runs the action for the pending request kind and then clears the
 *   request argument. Kind 1 resets a shared state block, kind 5 opens the
 *   menu chosen by D_0019C31C and clears that choice, kind 6 passes the
 *   argument to func_0A9688. Kind 7 resets two flow values, takes the argument
 *   as slot when none is set, copies and loads the profile of the slot when a
 *   slot is set and D_0019C324 is nonzero, and applies the sound and screen
 *   settings.
 * Evidence: func_0251D0 copies item records into the profile D_001A2F34,
 *   func_0259A0 loads settings from a profile slot, func_024F38 sets the
 *   volumes and the output mode, and func_024FA8 sets the widescreen flag.
 *   Other functions compare the first word of D_001DEC68 with the numbers 1, 4
 *   and 6. The names of the request kinds are not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0183D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0183D0 */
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

extern Request D_001DEC68;
extern int D_0019C300;
extern int D_0019C308;
extern int D_0019C30C;
extern int D_0019C31C;
extern unsigned char D_0019C324;
extern ProfileRef D_001A2F34;
extern LevelInfo *D_001E0428;

extern "C" {
extern void func_0A9600(void);
extern void func_0A9688(int argument);
extern void func_018A68(void);
extern void func_029140(int menu);
extern void func_10E8C8(unsigned char value);
extern void func_0251D0(void);
extern int func_0259A0(int slot, char *data);
extern void func_024F38(void);
extern void func_024FA8(void);

void func_0183D0(void);
}

inline bool HasProfile()
{
    return D_0019C300 != 0 && D_0019C324;
}

void func_0183D0(void)
{
    switch (D_001DEC68.kind) {
    case 1:
        func_0A9600();
        break;
    case 5:
        func_029140(D_0019C31C);
        func_018A68();
        break;
    case 6:
        func_0A9688(D_001DEC68.argument);
        break;
    case 7:
        func_10E8C8(0);
        D_0019C308 = 0;
        D_0019C30C = 5;
        if (D_0019C300 == -1)
            D_0019C300 = D_001DEC68.argument;
        if (HasProfile()) {
            func_0251D0();
            func_0259A0(D_001E0428->slot, D_001A2F34.data);
        }
        func_024F38();
        func_024FA8();
        break;
    case 10:
        break;
    }
    D_001DEC68.argument = 0;
}
