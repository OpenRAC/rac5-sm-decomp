/* RAC5 role
 * Symbol: func_0E5C18
 * Name: SetupMatchPlayers
 * Kind: inferred
 * Subsystem: Multiplayer / Match setup
 * Confidence: medium
 * Behavior: Sets up a match once. For each of the two players it chooses a
 *   side, places the player, creates the model of the chosen skin with the
 *   variant of that side and sets the display name. Then it marks the setup as
 *   done and, when func_0E5970 returns 0, switches on the objects of two
 *   groups whose bit is set in the mask of the level and the current round
 *   mode. Returns 0 when the setup was done before or a model is missing, else
 *   1.
 * Evidence: func_0E5858 returns the player of an index, func_05E838 creates
 *   an object from a found entry, func_030AF8 attaches it to the player, and
 *   D_001172F1 stops a second run. The masks in D_0011A8C0 are selected by the
 *   level number, D_001172E8 and D_001172EC. What the two groups contain and
 *   what the counters D_001172F4 and D_001172F8 stand for in the game is not
 *   established. One marked statement of the source is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E5C18; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E5C18 */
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

extern int D_001172E8;
extern unsigned char D_001172F0;
extern int D_001172F4;
extern Profile *D_00104198;
extern List *D_00116F80;
extern int D_001172EC;
extern unsigned char D_001172F1;
extern int D_001172F8;
extern unsigned int D_00117308[];
extern unsigned char D_00117348[][2];
extern unsigned int D_0011A8C0[][3][2];
extern const NameKeys D_001306D8;
extern const char D_001306E0[];
extern int D_00131510;
extern int D_0013F4F4;

extern int sprintf(char *out, const char *format, ...);
extern Object *func_05E838(Entry *entry, unsigned int key, float *matrix, int flags);
extern int func_030AF8(Player *player, Object *object, int mode);
extern void func_063E90(Thing *thing);
extern void func_0646B8(Thing *thing);
extern char *func_0E2118(int id);
extern Player *func_0E5858(int index);
extern int func_0E5970(void);
extern int func_0E59B8(void);
extern void func_0E6BA8(Player *player, float *matrix);
extern int func_0E7C08(int side, Player *player);
extern int func_0E8E38(Player *player, const char *name);
extern void func_0E98B0(Player *player);

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_00116F80->count; i++) {
        if (D_00116F80->items[i].key == key)
            return &D_00116F80->items[i];
    }
    return 0;
}

static inline Object *SpawnKeyed(unsigned int find, unsigned int key, float *matrix, int flags)
{
    Entry *found = FindEntry(find);

    if (found == 0)
        return 0;
    return func_05E838(found, key, matrix, flags);
}

static inline int IsActive(int level, int bit)
{
    return (1 << bit) & D_0011A8C0[level][D_001172E8][D_001172EC];
}

static inline Profile *GetProfile(int index)
{
    return &D_00104198[index];
}

static inline int NextSide(void)
{
    int side;

    if (func_0E59B8()) {
        side = D_001172F8++ & 1;
    } else {
        side = 0;
        D_001172F8++;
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
                func_063E90(thing);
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
                func_0646B8(thing);
            thing = (Thing *)((char *)thing + (thing->extra_62 * 8 + 0x64));
        }
    }
}

int func_0E5C18(void)
{
    unsigned int i;

    if (D_001172F1)
        return 0;
    for (i = 0; i < 2; i++) {
        float matrix[16];
        Player *player = func_0E5858(i);
        int side = NextSide();
        int skin;
        Object *object;

        skin = GetProfile(i)->skin;
        player->side = side;
        func_0E6BA8(player, matrix);
        func_0E7C08(player->side, player);
        func_0E98B0(player);
        object = SpawnKeyed(0xC7358C6B, D_00117308[skin], matrix, 0xFF);
        if (object == 0)
            return 0;
        object->variant = D_00117348[skin][side];
        func_030AF8(player, object, 1);
        {
            char name[32];
            NameKeys names = D_001306D8;

            sprintf(name, D_001306E0, func_0E2118(names.key[i]));
            func_0E8E38(player, name);
        }
    }
    D_001172F0 = 1;
    D_001172F1 = 1;
    D_001172F4 = 1;
    if (D_0013F4F4)
        D_001172F4 = 2;
    if (func_0E5970() == 0) {
        int level = D_00131510 - 16;

        /* FAKEMATCH: reads the index of the round mode and nobody uses the value. The registers of both group loops
         * show one more use of D_001172E8 in front of them; retail holds no instruction of it. That it is a plain
         * read, and its place, are a guess. */
        i = D_001172E8;
        StartFirst(D_00116F80->first, D_00116F80->first_count, level);
        StartSecond(D_00116F80->second, D_00116F80->second_count, level);
    }
    return 1;
}
