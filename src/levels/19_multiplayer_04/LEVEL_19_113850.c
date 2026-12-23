/* RAC5 role
 * Symbol: func_113850
 * Name: SetupMatchPlayers
 * Kind: inferred
 * Subsystem: Multiplayer / Match setup
 * Confidence: medium
 * Behavior: Sets up a match once. For each of the two players it chooses a
 *   side, places the player, creates the model of the chosen skin with the
 *   variant of that side and sets the display name. Then it marks the setup as
 *   done and, when func_1135A8 returns 0, switches on the objects of two
 *   groups whose bit is set in the mask of the level and the current round
 *   mode. Returns 0 when the setup was done before or a model is missing, else
 *   1.
 * Evidence: func_113490 returns the player of an index, func_06F898 creates
 *   an object from a found entry, func_035AA0 attaches it to the player, and
 *   D_001B5DB1 stops a second run. The masks in D_001B9390 are selected by the
 *   level number, D_001B5DA8 and D_001B5DAC. What the two groups contain and
 *   what the counters D_001B5DB4 and D_001B5DB8 stand for in the game is not
 *   established. One marked statement of the source is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x113850; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x113850 */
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

extern int D_001B5DA8;
extern unsigned char D_001B5DB0;
extern int D_001B5DB4;
extern Profile *D_001A2C38;
extern List *D_001B5A20;
extern int D_001B5DAC;
extern unsigned char D_001B5DB1;
extern int D_001B5DB8;
extern unsigned int D_001B5DC8[];
extern unsigned char D_001B5E08[][2];
extern unsigned int D_001B9390[][3][2];
extern const NameKeys D_001D0868;
extern const char D_001D0870[];
extern int D_001D16A0;
extern int D_001E7CF4;

extern int sprintf(char *out, const char *format, ...);
extern Object *func_06F898(Entry *entry, unsigned int key, float *matrix, int flags);
extern int func_035AA0(Player *player, Object *object, int mode);
extern void func_075C80(Thing *thing);
extern void func_076500(Thing *thing);
extern char *func_10F9D0(int id);
extern Player *func_113490(int index);
extern int func_1135A8(void);
extern int func_1135F0(void);
extern void func_1149B0(Player *player, float *matrix);
extern int func_115A10(int side, Player *player);
extern int func_116CB0(Player *player, const char *name);
extern void func_117728(Player *player);

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001B5A20->count; i++) {
        if (D_001B5A20->items[i].key == key)
            return &D_001B5A20->items[i];
    }
    return 0;
}

static inline Object *SpawnKeyed(unsigned int find, unsigned int key, float *matrix, int flags)
{
    Entry *found = FindEntry(find);

    if (found == 0)
        return 0;
    return func_06F898(found, key, matrix, flags);
}

static inline int IsActive(int level, int bit)
{
    return (1 << bit) & D_001B9390[level][D_001B5DA8][D_001B5DAC];
}

static inline Profile *GetProfile(int index)
{
    return &D_001A2C38[index];
}

static inline int NextSide(void)
{
    int side;

    if (func_1135F0()) {
        side = D_001B5DB8++ & 1;
    } else {
        side = 0;
        D_001B5DB8++;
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
                func_075C80(thing);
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
                func_076500(thing);
            thing = (Thing *)((char *)thing + (thing->extra_62 * 8 + 0x64));
        }
    }
}

int func_113850(void)
{
    unsigned int i;

    if (D_001B5DB1)
        return 0;
    for (i = 0; i < 2; i++) {
        float matrix[16];
        Player *player = func_113490(i);
        int side = NextSide();
        int skin;
        Object *object;

        skin = GetProfile(i)->skin;
        player->side = side;
        func_1149B0(player, matrix);
        func_115A10(player->side, player);
        func_117728(player);
        object = SpawnKeyed(0xC7358C6B, D_001B5DC8[skin], matrix, 0xFF);
        if (object == 0)
            return 0;
        object->variant = D_001B5E08[skin][side];
        func_035AA0(player, object, 1);
        {
            char name[32];
            NameKeys names = D_001D0868;

            sprintf(name, D_001D0870, func_10F9D0(names.key[i]));
            func_116CB0(player, name);
        }
    }
    D_001B5DB0 = 1;
    D_001B5DB1 = 1;
    D_001B5DB4 = 1;
    if (D_001E7CF4)
        D_001B5DB4 = 2;
    if (func_1135A8() == 0) {
        int level = D_001D16A0 - 16;

        /* FAKEMATCH: reads the index of the round mode and nobody uses the value. The registers of both group loops
         * show one more use of D_001B5DA8 in front of them; retail holds no instruction of it. That it is a plain
         * read, and its place, are a guess. */
        i = D_001B5DA8;
        StartFirst(D_001B5A20->first, D_001B5A20->first_count, level);
        StartSecond(D_001B5A20->second, D_001B5A20->second_count, level);
    }
    return 1;
}
