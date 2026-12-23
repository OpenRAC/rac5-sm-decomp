/* RAC5 role
 * Symbol: func_017A78
 * Name: StartLevelModules
 * Kind: descriptive
 * Subsystem: Level start-up
 * Confidence: high
 * Behavior: Starts the engine modules of a multiplayer level. It resets
 *   three parts of the level globals, loads the hero skins and the banks of
 *   the level archive, using the cooperative archive when the match is not
 *   competitive and the level is not 20, and calls the start functions of many
 *   modules. A table chosen by the level number gives the sizes and counts of
 *   the animation cursor pools. It then starts drawing, lights and effects,
 *   clears the message text, stores the level number and state 2, and releases
 *   the load buffer. Returns whether the banks were loaded.
 * Evidence: D_001D16A8 and D_001D16D8 are the paths of the level archive and
 *   of its coop version, func_07B7D0 is ANIM_Init with a list of cursor pool
 *   sizes and counts, func_07DF08 is LIGHT_Init, func_015DF8 is the accepted
 *   level start-up routine, and the caller waits for the handshake when the
 *   result is not zero. The default path is also set before the test, where no
 *   statement reads it; the game loads the high half of its address there.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x017A78; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x017A78 */
typedef struct {
    int size;
    unsigned int count;
} CursorPool;

typedef struct {
    CursorPool pools[1];
} CursorPools1;

typedef struct {
    CursorPool pools[3];
} CursorPools3;

typedef struct {
    CursorPool pools[4];
} CursorPools4;

typedef struct {
    CursorPool pools[5];
} CursorPools5;

typedef struct {
    CursorPool pools[6];
} CursorPools6;

typedef struct {
    char pad_000[8];
    int level;
    char pad_00C[0xC];
    int state;
    char pad_01C[0x58];
    char message[0x100];
    char pad_174[0x14];
    int competitive;
} LevelGlobals;

typedef struct {
    LevelGlobals *current;
} LevelGlobalsRef;

extern LevelGlobalsRef D_001E0228;
extern int D_001D16A0;
extern char D_001D16A8[];
extern char D_001D16D8[];
extern const CursorPools5 D_001C2120;
extern const CursorPools6 D_001C2148;
extern const CursorPools5 D_001C2178;
extern const CursorPools5 D_001C21A0;
extern const CursorPools5 D_001C21C8;
extern const CursorPools5 D_001C21F0;
extern const CursorPools4 D_001C2218;
extern const CursorPools6 D_001C2238;
extern const CursorPools3 D_001C2268;
extern const CursorPools5 D_001C2280;
extern const CursorPools1 D_001C22A8;
extern const CursorPools4 D_001C22B0;
extern const CursorPools1 D_001C22D0;
extern const CursorPools1 D_001C22D8;
extern const CursorPools1 D_001C22E0;

extern void func_110108(unsigned int value);
extern int func_111CD0(int record);
extern int func_110E00(int value);
extern void func_08FA20(int size);
extern void func_02CB50(void);
extern int func_02CDF0(void);
extern int func_107898(const char *name);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int size);
extern void func_017A28(int status);
extern int func_078F40(void);
extern int func_079D88(int callback);
extern void func_08E8F8(void);
extern void func_016440(void);
extern void func_032E38(void);
extern void func_027710(void);
extern void func_018478(void);
extern void func_000680(void);
extern void func_002168(void);
extern void func_011750(void);
extern void func_0298B8(void);
extern void func_0118B8(void);
extern void func_0809D0(void);
extern void func_081758(void);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_0855A0(void);
extern void func_07DF08(void);
extern void func_081520(void);
extern void func_02D120(void);
extern void func_015C78(void);
extern void func_015B38(void);
extern void func_018850(void);
extern void func_07BAE8(void);
extern void func_027538(void);
extern void func_08FA80(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);
extern void func_07B7D0(const CursorPool *pools, int count);
extern int func_108DE8(char *record);
extern void func_015DF8(void *name);

static __inline__ void StartLevel(int level, int state)
{
    D_001E0228.current->message[0] = 0;
    D_001E0228.current->level = level;
    D_001E0228.current->state = state;
}

static __inline__ void CreatePools1(CursorPools1 list)
{
    func_07B7D0(list.pools, 1);
}

static __inline__ void CreatePools3(CursorPools3 list)
{
    func_07B7D0(list.pools, 3);
}

static __inline__ void CreatePools4(CursorPools4 list)
{
    func_07B7D0(list.pools, 4);
}

static __inline__ void CreatePools5(CursorPools5 list)
{
    func_07B7D0(list.pools, 5);
}

static __inline__ void CreatePools6(CursorPools6 list)
{
    func_07B7D0(list.pools, 6);
}

int func_017A78(void)
{
    int loaded = 1;
    int level;
    char *name = D_001D16A8; /* FAKEMATCH: the first value is never read; it only accounts for half of its address, which retail forms before the first call; without it the code is 8 bytes longer */ /* default; both arms below set it again, but the game loads the high half of this address before the first call */

    func_110108((int)D_001E0228.current + 0x14FC0);
    func_111CD0((int)D_001E0228.current + 0x150BC);
    func_110E00((int)D_001E0228.current + 0x150BC);
    func_08FA20(0x20000);
    func_02CB50();
    func_02CDF0();
    if (D_001E0228.current->competitive == 0 && D_001D16A0 != 20)
        name = D_001D16D8;
    else
        name = D_001D16A8;
    level = D_001D16A0;
    if (!func_107898(name))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    func_078F40();
    func_079D88((int)func_017A28);
    func_08E8F8();
    func_016440();
    func_032E38();
    func_027710();
    func_018478();
    func_000680();
    func_002168();
    func_011750();
    func_0298B8();
    func_0118B8();

    switch (level) {
    case 1: {
        CreatePools5(D_001C2120);
        break;
    }
    case 2: {
        CreatePools6(D_001C2148);
        break;
    }
    case 3: {
        CreatePools5(D_001C2178);
        break;
    }
    case 4: {
        CreatePools5(D_001C21A0);
        break;
    }
    case 5: {
        CreatePools5(D_001C21C8);
        break;
    }
    case 6: {
        CreatePools5(D_001C21F0);
        break;
    }
    case 7: {
        CreatePools4(D_001C2218);
        break;
    }
    case 8: {
        CreatePools6(D_001C2238);
        break;
    }
    case 9: {
        CreatePools3(D_001C2268);
        break;
    }
    case 10: {
        CreatePools5(D_001C2280);
        break;
    }
    case 22:
    case 23: {
        CreatePools1(D_001C22A8);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        CreatePools4(D_001C22B0);
        break;
    }
    case 20: {
        CreatePools1(D_001C22D0);
        break;
    }
    case 15:
    case 21: {
        CreatePools1(D_001C22E0);
        break;
    }
    case 12:
    case 24: {
        CreatePools1(D_001C22D8);
        break;
    }
    default: {
        CreatePools1(D_001C22D8);
        break;
    }
    }

    func_0809D0();
    func_081758();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_0855A0();
    func_07DF08();
    func_108DE8((char *)0x41);
    func_081520();
    func_02D120();
    func_015C78();
    func_015DF8(D_001D16A8);
    func_015B38();
    func_018850();
    func_07BAE8();
    StartLevel(D_001D16A0, 2);
    func_027538();
    func_08FA80();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
