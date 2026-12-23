/* RAC5 role
 * Symbol: func_1130A8
 * Name: SetUpMatch
 * Kind: descriptive
 * Subsystem: Multiplayer / Match
 * Confidence: medium
 * Behavior: Sets up a multiplayer match once. It places the two players,
 *   gives each the model and name of the chosen skin, sets the round count
 *   to one or two, and switches on the object groups that belong to the
 *   current level when the rules use them. Returns 0 when it has run before
 *   or a model cannot be made, otherwise 1.
 * Evidence: D_001B4C31 marks that the function has run. func_112CE8 gives
 *   the player, the skin selects the model key in D_001B4C48, and
 *   D_001B48A0 lists the two object groups. The meaning of the round count
 *   and of func_112E00 is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1130A8; 5 USA placements
 */

/* USA LEVEL_16.REL:0x1130A8, 984 bytes, 5 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 984 bytes; 27 differing words by position, 28 after alignment; first difference
 * +0x180. No matching credit.
 * Remaining difference: the choice of reload registers in the two group loops. One read of
 * D_001B4C28 before the second loop whose value nobody uses makes the body exact, but
 * retail shows no instruction of it (blocker 19).
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_16:0x1130A8 -- sets up a match once: places the two players with their models and names, picks the round mode and switches on the objects that belong to the current rules. */
typedef struct {
    char pad_00[0x47];
    unsigned char variant;
} Object;

typedef struct {
    char pad_00[0xFC];
    int side;
} Player;

typedef struct {
    char pad_00[0x28];
    short skin;
    char pad_2A[0x5CE];
} Profile;

typedef struct {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[0x1C];
} Entry;

typedef struct {
    char pad_00[0x51];
    unsigned char extra_51;
    unsigned char bit_52;
    char pad_53[0xD];
    unsigned char bit_60;
    char pad_61;
    unsigned char extra_62;
} Thing;

typedef struct {
    char pad_00[0x10];
    char *things;
    unsigned int count;
} Group;

typedef struct {
    char pad_00[0x14];
    Group *first;
    int first_count;
    char pad_1C[8];
    Group *second;
    int second_count;
    char pad_2C[8];
    Entry *items;
    unsigned int count;
} List;

typedef struct {
    int key[2];
} NameKeys;

typedef struct { int round; char pad2C[4]; unsigned char ready; char pad31[3]; int count; } Match;
extern Match D_001B4C28;
extern Profile *D_001A1AB8;
extern List *D_001B48A0;
extern int D_001B4C2C;
extern unsigned char D_001B4C31;
extern int D_001B4C38;
extern unsigned int D_001B4C48[];
extern unsigned char D_001B4C88[][2];
extern unsigned int D_001B8210[][3][2];
extern const NameKeys D_001CF668;
extern const char D_001CF670[];
extern int D_001D04A0;
extern int D_001E7B74;

extern int sprintf(char *out, const char *format, ...);
extern Object *func_06F830(Entry *entry, unsigned int key, float *matrix, int flags);
extern int func_036710(Player *player, Object *object, int mode);
extern void func_075B00(Thing *thing);
extern void func_076328(Thing *thing);
extern char *func_10F330(int id);
extern Player *func_112CE8(int index);
extern int func_112E00(void);
extern int func_112E48(void);
extern void func_114208(Player *player, float *matrix);
extern int func_115268(int side, Player *player);
extern int func_116538(Player *player, const char *name);
extern void func_116FC8(Player *player);

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001B48A0->count; i++) {
        if (D_001B48A0->items[i].key == key)
            return &D_001B48A0->items[i];
    }
    return 0;
}

static inline Object *SpawnKeyed(unsigned int find, unsigned int key, float *matrix, int flags)
{
    Entry *found = FindEntry(find);

    if (found == 0)
        return 0;
    return func_06F830(found, key, matrix, flags);
}

static inline int IsActive(int level, int bit)
{
    return (1 << bit) & D_001B8210[level][D_001B4C28.round][D_001B4C2C];
}

static inline Profile *GetProfile(int index)
{
    return &D_001A1AB8[index];
}

static inline int NextSide(void)
{
    int side;

    if (func_112E48()) {
        side = D_001B4C38++ & 1;
    } else {
        side = 0;
        D_001B4C38++;
    }
    return side;
}

static inline void StartFirst(Group *group, int count, int level)
{
    Group *end = group + count;

    for (; group != end; group++) {
        Thing *thing = (Thing *)group->things;
        unsigned int j;

        for (j = 0; j < group->count; j++) {
            if (IsActive(level, thing->bit_52))
                func_075B00(thing);
            thing = (Thing *)((char *)thing + (thing->extra_51 * 8 + 0x54));
        }
    }
}

static inline void StartSecond(Group *group, int count, int level)
{
    Group *end = group + count;

    for (; group != end; group++) {
        Thing *thing = (Thing *)group->things;
        unsigned int j;

        for (j = 0; j < group->count; j++) {
            if (IsActive(level, thing->bit_60))
                func_076328(thing);
            thing = (Thing *)((char *)thing + (thing->extra_62 * 8 + 0x64));
        }
    }
}

int func_1130A8(void)
{
    unsigned int i;

    if (D_001B4C31)
        return 0;
    for (i = 0; i < 2; i++) {
        float matrix[16];
        Player *player = func_112CE8(i);
        int side = NextSide();
        int skin;
        Object *object;

        skin = GetProfile(i)->skin;
        player->side = side;
        func_114208(player, matrix);
        func_115268(player->side, player);
        func_116FC8(player);
        object = SpawnKeyed(0xC7358C6B, D_001B4C48[skin], matrix, 0xFF);
        if (object == 0)
            return 0;
        object->variant = D_001B4C88[skin][side];
        func_036710(player, object, 1);
        {
            char name[32];
            NameKeys names = D_001CF668;

            sprintf(name, D_001CF670, func_10F330(names.key[i]));
            func_116538(player, name);
        }
    }
    D_001B4C28.ready = 1;
    D_001B4C31 = 1;
    D_001B4C28.count = 1;
    if (D_001E7B74)
        D_001B4C28.count = 2;
    if (func_112E00() == 0) {
        int level = D_001D04A0 - 16;
        StartFirst(D_001B48A0->first, D_001B48A0->first_count, level);
        StartSecond(D_001B48A0->second, D_001B48A0->second_count, level);
    }
    return 1;
}
