/* RAC5 role
 * Symbol: func_015B60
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
 * Evidence: D_00131518 and D_00131540 are the paths of the level archive and
 *   of its coop version, func_068F58 is ANIM_Init with a list of cursor pool
 *   sizes and counts, func_06B690 is LIGHT_Init, func_013FF0 is the accepted
 *   level start-up routine, and the caller waits for the handshake when the
 *   result is not zero. The default path is also set before the test, where no
 *   statement reads it; the game loads the high half of its address there.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x015B60; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x015B60 */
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

extern LevelGlobalsRef D_00137A28;
extern int D_00131510;
extern char D_00131518[];
extern char D_00131540[];
extern const CursorPools5 D_00121FA0;
extern const CursorPools6 D_00121FC8;
extern const CursorPools5 D_00121FF8;
extern const CursorPools5 D_00122020;
extern const CursorPools5 D_00122048;
extern const CursorPools5 D_00122070;
extern const CursorPools4 D_00122098;
extern const CursorPools6 D_001220B8;
extern const CursorPools3 D_001220E8;
extern const CursorPools5 D_00122100;
extern const CursorPools1 D_00122128;
extern const CursorPools4 D_00122130;
extern const CursorPools1 D_00122150;
extern const CursorPools1 D_00122158;
extern const CursorPools1 D_00122160;

extern void func_0E2850(unsigned int value);
extern int func_0E4418(int record);
extern int func_0E3548(int value);
extern void func_07A888(int size);
extern void func_0298B0(void);
extern int func_029B50(void);
extern int func_0DEF40(const char *name);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int size);
extern void func_015B10(int status);
extern int func_0666C8(void);
extern int func_067510(int callback);
extern void func_079968(void);
extern void func_014638(void);
extern void func_02DE90(void);
extern void func_024670(void);
extern void func_016530(void);
extern void func_000668(void);
extern void func_002128(void);
extern void func_011710(void);
extern void func_026618(void);
extern void func_011828(void);
extern void func_06DE68(void);
extern void func_06EAE0(void);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_072928(void);
extern void func_06B690(void);
extern void func_06E9B8(void);
extern void func_029E80(void);
extern void func_013E70(void);
extern void func_013D30(void);
extern void func_016908(void);
extern void func_069270(void);
extern void func_024498(void);
extern void func_07A8E8(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);
extern void func_068F58(const CursorPool *pools, int count);
extern int func_0E0490(char *record);
extern void func_013FF0(void *name);

static __inline__ void StartLevel(int level, int state)
{
    D_00137A28.current->message[0] = 0;
    D_00137A28.current->level = level;
    D_00137A28.current->state = state;
}

static __inline__ void CreatePools1(CursorPools1 list)
{
    func_068F58(list.pools, 1);
}

static __inline__ void CreatePools3(CursorPools3 list)
{
    func_068F58(list.pools, 3);
}

static __inline__ void CreatePools4(CursorPools4 list)
{
    func_068F58(list.pools, 4);
}

static __inline__ void CreatePools5(CursorPools5 list)
{
    func_068F58(list.pools, 5);
}

static __inline__ void CreatePools6(CursorPools6 list)
{
    func_068F58(list.pools, 6);
}

int func_015B60(void)
{
    int loaded = 1;
    int level;
    char *name = D_00131518; /* FAKEMATCH: the first value is never read; it only accounts for half of its address, which retail forms before the first call; without it the code is 8 bytes longer */ /* default; both arms below set it again, but the game loads the high half of this address before the first call */

    func_0E2850((int)D_00137A28.current + 0x14FC0);
    func_0E4418((int)D_00137A28.current + 0x150BC);
    func_0E3548((int)D_00137A28.current + 0x150BC);
    func_07A888(0x20000);
    func_0298B0();
    func_029B50();
    if (D_00137A28.current->competitive == 0 && D_00131510 != 20)
        name = D_00131540;
    else
        name = D_00131518;
    level = D_00131510;
    if (!func_0DEF40(name))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    func_0666C8();
    func_067510((int)func_015B10);
    func_079968();
    func_014638();
    func_02DE90();
    func_024670();
    func_016530();
    func_000668();
    func_002128();
    func_011710();
    func_026618();
    func_011828();

    switch (level) {
    case 1: {
        CreatePools5(D_00121FA0);
        break;
    }
    case 2: {
        CreatePools6(D_00121FC8);
        break;
    }
    case 3: {
        CreatePools5(D_00121FF8);
        break;
    }
    case 4: {
        CreatePools5(D_00122020);
        break;
    }
    case 5: {
        CreatePools5(D_00122048);
        break;
    }
    case 6: {
        CreatePools5(D_00122070);
        break;
    }
    case 7: {
        CreatePools4(D_00122098);
        break;
    }
    case 8: {
        CreatePools6(D_001220B8);
        break;
    }
    case 9: {
        CreatePools3(D_001220E8);
        break;
    }
    case 10: {
        CreatePools5(D_00122100);
        break;
    }
    case 22:
    case 23: {
        CreatePools1(D_00122128);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        CreatePools4(D_00122130);
        break;
    }
    case 20: {
        CreatePools1(D_00122150);
        break;
    }
    case 15:
    case 21: {
        CreatePools1(D_00122160);
        break;
    }
    case 12:
    case 24: {
        CreatePools1(D_00122158);
        break;
    }
    default: {
        CreatePools1(D_00122158);
        break;
    }
    }

    func_06DE68();
    func_06EAE0();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_072928();
    func_06B690();
    func_0E0490((char *)0x41);
    func_06E9B8();
    func_029E80();
    func_013E70();
    func_013FF0(D_00131518);
    func_013D30();
    func_016908();
    func_069270();
    StartLevel(D_00131510, 2);
    func_024498();
    func_07A8E8();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
