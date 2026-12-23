/* RAC5 role
 * Symbol: func_0173C8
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
 * Evidence: D_001D1A28 and D_001D1A58 are the paths of the level archive and
 *   of its coop version, func_07AC68 is ANIM_Init with a list of cursor pool
 *   sizes and counts, func_07D3A0 is LIGHT_Init, func_015748 is the accepted
 *   level start-up routine, and the caller waits for the handshake when the
 *   result is not zero. The default path is also set before the test, where no
 *   statement reads it; the game loads the high half of its address there.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0173C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0173C8 */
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

extern LevelGlobalsRef D_001E0428;
extern int D_001D1A20;
extern char D_001D1A28[];
extern char D_001D1A58[];
extern const CursorPools5 D_001C24A0;
extern const CursorPools6 D_001C24C8;
extern const CursorPools5 D_001C24F8;
extern const CursorPools5 D_001C2520;
extern const CursorPools5 D_001C2548;
extern const CursorPools5 D_001C2570;
extern const CursorPools4 D_001C2598;
extern const CursorPools6 D_001C25B8;
extern const CursorPools3 D_001C25E8;
extern const CursorPools5 D_001C2600;
extern const CursorPools1 D_001C2628;
extern const CursorPools4 D_001C2630;
extern const CursorPools1 D_001C2650;
extern const CursorPools1 D_001C2658;
extern const CursorPools1 D_001C2660;

extern void func_10E718(unsigned int value);
extern int func_1102E0(int record);
extern int func_10F410(int value);
extern void func_08F1A0(int size);
extern void func_02C358(void);
extern int func_02C5F8(void);
extern int func_105EA8(const char *name);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int size);
extern void func_017378(int status);
extern int func_0783D8(void);
extern int func_079220(int callback);
extern void func_08E078(void);
extern void func_015D90(void);
extern void func_032378(void);
extern void func_027118(void);
extern void func_017DC0(void);
extern void func_000680(void);
extern void func_0021D8(void);
extern void func_0117C0(void);
extern void func_0290C0(void);
extern void func_011928(void);
extern void func_07FE68(void);
extern void func_080BF0(void);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_084A38(void);
extern void func_07D3A0(void);
extern void func_0809B8(void);
extern void func_02C928(void);
extern void func_0155C8(void);
extern void func_015488(void);
extern void func_018198(void);
extern void func_07AF80(void);
extern void func_026F40(void);
extern void func_08F200(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);
extern void func_07AC68(const CursorPool *pools, int count);
extern int func_1073F8(char *record);
extern void func_015748(void *name);

static __inline__ void StartLevel(int level, int state)
{
    D_001E0428.current->message[0] = 0;
    D_001E0428.current->level = level;
    D_001E0428.current->state = state;
}

static __inline__ void CreatePools1(CursorPools1 list)
{
    func_07AC68(list.pools, 1);
}

static __inline__ void CreatePools3(CursorPools3 list)
{
    func_07AC68(list.pools, 3);
}

static __inline__ void CreatePools4(CursorPools4 list)
{
    func_07AC68(list.pools, 4);
}

static __inline__ void CreatePools5(CursorPools5 list)
{
    func_07AC68(list.pools, 5);
}

static __inline__ void CreatePools6(CursorPools6 list)
{
    func_07AC68(list.pools, 6);
}

int func_0173C8(void)
{
    int loaded = 1;
    int level;
    char *name = D_001D1A28; /* FAKEMATCH: the first value is never read; it only accounts for half of its address, which retail forms before the first call; without it the code is 8 bytes longer */ /* default; both arms below set it again, but the game loads the high half of this address before the first call */

    func_10E718((int)D_001E0428.current + 0x14FC0);
    func_1102E0((int)D_001E0428.current + 0x150BC);
    func_10F410((int)D_001E0428.current + 0x150BC);
    func_08F1A0(0x20000);
    func_02C358();
    func_02C5F8();
    if (D_001E0428.current->competitive == 0 && D_001D1A20 != 20)
        name = D_001D1A58;
    else
        name = D_001D1A28;
    level = D_001D1A20;
    if (!func_105EA8(name))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    func_0783D8();
    func_079220((int)func_017378);
    func_08E078();
    func_015D90();
    func_032378();
    func_027118();
    func_017DC0();
    func_000680();
    func_0021D8();
    func_0117C0();
    func_0290C0();
    func_011928();

    switch (level) {
    case 1: {
        CreatePools5(D_001C24A0);
        break;
    }
    case 2: {
        CreatePools6(D_001C24C8);
        break;
    }
    case 3: {
        CreatePools5(D_001C24F8);
        break;
    }
    case 4: {
        CreatePools5(D_001C2520);
        break;
    }
    case 5: {
        CreatePools5(D_001C2548);
        break;
    }
    case 6: {
        CreatePools5(D_001C2570);
        break;
    }
    case 7: {
        CreatePools4(D_001C2598);
        break;
    }
    case 8: {
        CreatePools6(D_001C25B8);
        break;
    }
    case 9: {
        CreatePools3(D_001C25E8);
        break;
    }
    case 10: {
        CreatePools5(D_001C2600);
        break;
    }
    case 22:
    case 23: {
        CreatePools1(D_001C2628);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        CreatePools4(D_001C2630);
        break;
    }
    case 20: {
        CreatePools1(D_001C2650);
        break;
    }
    case 15:
    case 21: {
        CreatePools1(D_001C2660);
        break;
    }
    case 12:
    case 24: {
        CreatePools1(D_001C2658);
        break;
    }
    default: {
        CreatePools1(D_001C2658);
        break;
    }
    }

    func_07FE68();
    func_080BF0();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_084A38();
    func_07D3A0();
    func_1073F8((char *)0x41);
    func_0809B8();
    func_02C928();
    func_0155C8();
    func_015748(D_001D1A28);
    func_015488();
    func_018198();
    func_07AF80();
    StartLevel(D_001D1A20, 2);
    func_026F40();
    func_08F200();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
