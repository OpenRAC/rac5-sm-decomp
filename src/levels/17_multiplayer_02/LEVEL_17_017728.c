/* RAC5 role
 * Symbol: func_017728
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
 * Evidence: D_001C3928 and D_001C3958 are the paths of the level archive and
 *   of its coop version, func_07BD60 is ANIM_Init with a list of cursor pool
 *   sizes and counts, func_07E498 is LIGHT_Init, func_015A58 is the accepted
 *   level start-up routine, and the caller waits for the handshake when the
 *   result is not zero. The default path is also set before the test, where no
 *   statement reads it; the game loads the high half of its address there.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x017728; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x017728 */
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

extern LevelGlobalsRef D_001D13A8;
extern int D_001C3920;
extern char D_001C3928[];
extern char D_001C3958[];
extern const CursorPools5 D_001B43A0;
extern const CursorPools6 D_001B43C8;
extern const CursorPools5 D_001B43F8;
extern const CursorPools5 D_001B4420;
extern const CursorPools5 D_001B4448;
extern const CursorPools5 D_001B4470;
extern const CursorPools4 D_001B4498;
extern const CursorPools6 D_001B44B8;
extern const CursorPools3 D_001B44E8;
extern const CursorPools5 D_001B4500;
extern const CursorPools1 D_001B4528;
extern const CursorPools4 D_001B4530;
extern const CursorPools1 D_001B4550;
extern const CursorPools1 D_001B4558;
extern const CursorPools1 D_001B4560;

extern void func_10EFE0(unsigned int value);
extern int func_110BA8(int record);
extern int func_10FCD8(int value);
extern void func_08F688(int size);
extern void func_02C728(void);
extern int func_02C9C8(void);
extern int func_106770(const char *name);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int size);
extern void func_0176D8(int status);
extern int func_0794D0(void);
extern int func_07A318(int callback);
extern void func_08E558(void);
extern void func_0160A0(void);
extern void func_0333F0(void);
extern void func_0274E8(void);
extern void func_0180F8(void);
extern void func_000680(void);
extern void func_002168(void);
extern void func_011750(void);
extern void func_029490(void);
extern void func_0118B8(void);
extern void func_080F60(void);
extern void func_081CE8(void);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_085B30(void);
extern void func_07E498(void);
extern void func_081AB0(void);
extern void func_02CCF8(void);
extern void func_0158D8(void);
extern void func_015798(void);
extern void func_0184D0(void);
extern void func_07C078(void);
extern void func_027310(void);
extern void func_08F6E8(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);
extern void func_07BD60(const CursorPool *pools, int count);
extern int func_107CC0(char *record);
extern void func_015A58(void *name);

static __inline__ void StartLevel(int level, int state)
{
    D_001D13A8.current->message[0] = 0;
    D_001D13A8.current->level = level;
    D_001D13A8.current->state = state;
}

static __inline__ void CreatePools1(CursorPools1 list)
{
    func_07BD60(list.pools, 1);
}

static __inline__ void CreatePools3(CursorPools3 list)
{
    func_07BD60(list.pools, 3);
}

static __inline__ void CreatePools4(CursorPools4 list)
{
    func_07BD60(list.pools, 4);
}

static __inline__ void CreatePools5(CursorPools5 list)
{
    func_07BD60(list.pools, 5);
}

static __inline__ void CreatePools6(CursorPools6 list)
{
    func_07BD60(list.pools, 6);
}

int func_017728(void)
{
    int loaded = 1;
    int level;
    char *name = D_001C3928; /* FAKEMATCH: the first value is never read; it only accounts for half of its address, which retail forms before the first call; without it the code is 8 bytes longer */ /* default; both arms below set it again, but the game loads the high half of this address before the first call */

    func_10EFE0((int)D_001D13A8.current + 0x14FC0);
    func_110BA8((int)D_001D13A8.current + 0x150BC);
    func_10FCD8((int)D_001D13A8.current + 0x150BC);
    func_08F688(0x20000);
    func_02C728();
    func_02C9C8();
    if (D_001D13A8.current->competitive == 0 && D_001C3920 != 20)
        name = D_001C3958;
    else
        name = D_001C3928;
    level = D_001C3920;
    if (!func_106770(name))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    func_0794D0();
    func_07A318((int)func_0176D8);
    func_08E558();
    func_0160A0();
    func_0333F0();
    func_0274E8();
    func_0180F8();
    func_000680();
    func_002168();
    func_011750();
    func_029490();
    func_0118B8();

    switch (level) {
    case 1: {
        CreatePools5(D_001B43A0);
        break;
    }
    case 2: {
        CreatePools6(D_001B43C8);
        break;
    }
    case 3: {
        CreatePools5(D_001B43F8);
        break;
    }
    case 4: {
        CreatePools5(D_001B4420);
        break;
    }
    case 5: {
        CreatePools5(D_001B4448);
        break;
    }
    case 6: {
        CreatePools5(D_001B4470);
        break;
    }
    case 7: {
        CreatePools4(D_001B4498);
        break;
    }
    case 8: {
        CreatePools6(D_001B44B8);
        break;
    }
    case 9: {
        CreatePools3(D_001B44E8);
        break;
    }
    case 10: {
        CreatePools5(D_001B4500);
        break;
    }
    case 22:
    case 23: {
        CreatePools1(D_001B4528);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        CreatePools4(D_001B4530);
        break;
    }
    case 20: {
        CreatePools1(D_001B4550);
        break;
    }
    case 15:
    case 21: {
        CreatePools1(D_001B4560);
        break;
    }
    case 12:
    case 24: {
        CreatePools1(D_001B4558);
        break;
    }
    default: {
        CreatePools1(D_001B4558);
        break;
    }
    }

    func_080F60();
    func_081CE8();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_085B30();
    func_07E498();
    func_107CC0((char *)0x41);
    func_081AB0();
    func_02CCF8();
    func_0158D8();
    func_015A58(D_001C3928);
    func_015798();
    func_0184D0();
    func_07C078();
    StartLevel(D_001C3920, 2);
    func_027310();
    func_08F6E8();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
