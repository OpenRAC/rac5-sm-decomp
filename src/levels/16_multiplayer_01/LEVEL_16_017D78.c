/* RAC5 role
 * Symbol: func_017D78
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
 * Evidence: D_001D04A8 and D_001D04D8 are the paths of the level archive and
 *   of its coop version, func_07B2E8 is ANIM_Init with a list of cursor pool
 *   sizes and counts, func_07DA58 is LIGHT_Init, func_016038 is the accepted
 *   level start-up routine, and the caller waits for the handshake when the
 *   result is not zero. The default path is also set before the test, where no
 *   statement reads it; the game loads the high half of its address there.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x017D78; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x017D78 */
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

extern LevelGlobalsRef D_001E00A8;
extern int D_001D04A0;
extern char D_001D04A8[];
extern char D_001D04D8[];
extern const CursorPools5 D_001C0F20;
extern const CursorPools6 D_001C0F48;
extern const CursorPools5 D_001C0F78;
extern const CursorPools5 D_001C0FA0;
extern const CursorPools5 D_001C0FC8;
extern const CursorPools5 D_001C0FF0;
extern const CursorPools4 D_001C1018;
extern const CursorPools6 D_001C1038;
extern const CursorPools3 D_001C1068;
extern const CursorPools5 D_001C1080;
extern const CursorPools1 D_001C10A8;
extern const CursorPools4 D_001C10B0;
extern const CursorPools1 D_001C10D0;
extern const CursorPools1 D_001C10D8;
extern const CursorPools1 D_001C10E0;

extern void func_10FA68(unsigned int value);
extern int func_111630(int record);
extern int func_110760(int value);
extern void func_090190(int size);
extern void func_02CDA8(void);
extern int func_02D048(void);
extern int func_1071F8(const char *name);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int size);
extern void func_017D28(int status);
extern int func_078A58(void);
extern int func_0798A0(int callback);
extern void func_08F060(void);
extern void func_016680(void);
extern void func_033AA8(void);
extern void func_027B68(void);
extern void func_018778(void);
extern void func_000680(void);
extern void func_002168(void);
extern void func_011750(void);
extern void func_029B10(void);
extern void func_0118B8(void);
extern void func_080520(void);
extern void func_0812A8(void);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_0850F0(void);
extern void func_07DA58(void);
extern void func_081070(void);
extern void func_02D378(void);
extern void func_015EB8(void);
extern void func_015D78(void);
extern void func_018B50(void);
extern void func_07B600(void);
extern void func_027990(void);
extern void func_0901F0(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);
extern void func_07B2E8(const CursorPool *pools, int count);
extern int func_108748(char *record);
extern void func_016038(void *name);

static __inline__ void StartLevel(int level, int state)
{
    D_001E00A8.current->message[0] = 0;
    D_001E00A8.current->level = level;
    D_001E00A8.current->state = state;
}

static __inline__ void CreatePools1(CursorPools1 list)
{
    func_07B2E8(list.pools, 1);
}

static __inline__ void CreatePools3(CursorPools3 list)
{
    func_07B2E8(list.pools, 3);
}

static __inline__ void CreatePools4(CursorPools4 list)
{
    func_07B2E8(list.pools, 4);
}

static __inline__ void CreatePools5(CursorPools5 list)
{
    func_07B2E8(list.pools, 5);
}

static __inline__ void CreatePools6(CursorPools6 list)
{
    func_07B2E8(list.pools, 6);
}

int func_017D78(void)
{
    int loaded = 1;
    int level;
    char *name = D_001D04A8; /* FAKEMATCH: the first value is never read; it only accounts for half of its address, which retail forms before the first call; without it the code is 8 bytes longer */ /* default; both arms below set it again, but the game loads the high half of this address before the first call */

    func_10FA68((int)D_001E00A8.current + 0x14FC0);
    func_111630((int)D_001E00A8.current + 0x150BC);
    func_110760((int)D_001E00A8.current + 0x150BC);
    func_090190(0x20000);
    func_02CDA8();
    func_02D048();
    if (D_001E00A8.current->competitive == 0 && D_001D04A0 != 20)
        name = D_001D04D8;
    else
        name = D_001D04A8;
    level = D_001D04A0;
    if (!func_1071F8(name))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    func_078A58();
    func_0798A0((int)func_017D28);
    func_08F060();
    func_016680();
    func_033AA8();
    func_027B68();
    func_018778();
    func_000680();
    func_002168();
    func_011750();
    func_029B10();
    func_0118B8();

    switch (level) {
    case 1: {
        CreatePools5(D_001C0F20);
        break;
    }
    case 2: {
        CreatePools6(D_001C0F48);
        break;
    }
    case 3: {
        CreatePools5(D_001C0F78);
        break;
    }
    case 4: {
        CreatePools5(D_001C0FA0);
        break;
    }
    case 5: {
        CreatePools5(D_001C0FC8);
        break;
    }
    case 6: {
        CreatePools5(D_001C0FF0);
        break;
    }
    case 7: {
        CreatePools4(D_001C1018);
        break;
    }
    case 8: {
        CreatePools6(D_001C1038);
        break;
    }
    case 9: {
        CreatePools3(D_001C1068);
        break;
    }
    case 10: {
        CreatePools5(D_001C1080);
        break;
    }
    case 22:
    case 23: {
        CreatePools1(D_001C10A8);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        CreatePools4(D_001C10B0);
        break;
    }
    case 20: {
        CreatePools1(D_001C10D0);
        break;
    }
    case 15:
    case 21: {
        CreatePools1(D_001C10E0);
        break;
    }
    case 12:
    case 24: {
        CreatePools1(D_001C10D8);
        break;
    }
    default: {
        CreatePools1(D_001C10D8);
        break;
    }
    }

    func_080520();
    func_0812A8();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_0850F0();
    func_07DA58();
    func_108748((char *)0x41);
    func_081070();
    func_02D378();
    func_015EB8();
    func_016038(D_001D04A8);
    func_015D78();
    func_018B50();
    func_07B600();
    StartLevel(D_001D04A0, 2);
    func_027990();
    func_0901F0();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
