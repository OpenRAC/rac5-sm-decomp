/* RAC5 role
 * Symbol: func_112838
 * Name: SetupMatchPlayers
 * Kind: inferred
 * Subsystem: Multiplayer / Match setup
 * Confidence: medium
 * Behavior: Sets up a match once. For each of the two players it chooses a
 *   side, places the player, creates the model of the chosen skin with the
 *   variant of that side and sets the display name. Then it marks the setup as
 *   done and, when func_112590 returns 0, switches on the objects of two
 *   groups whose bit is set in the mask of the level and the current round
 *   mode. Returns 0 when the setup was done before or a model is missing, else
 *   1.
 * Evidence: func_112478 returns the player of an index, func_06FE68 creates
 *   an object from a found entry, func_036060 attaches it to the player, and
 *   D_001A8231 stops a second run. The masks in D_001AB810 are selected by the
 *   level number, D_001A8228 and D_001A822C. What the two groups contain and
 *   what the counters D_001A8234 and D_001A8238 stand for in the game is not
 *   established. One marked statement of the source is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x112838; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x112838 */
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

extern int D_001A8228;
extern unsigned char D_001A8230;
extern int D_001A8234;
extern Profile *D_001950B8;
extern List *D_001A7EA0;
extern int D_001A822C;
extern unsigned char D_001A8231;
extern int D_001A8238;
extern unsigned int D_001A8248[];
extern unsigned char D_001A8288[][2];
extern unsigned int D_001AB810[][3][2];
extern const NameKeys D_001C2AE8;
extern const char D_001C2AF0[];
extern int D_001C3920;
extern int D_001D8E74;

extern int sprintf(char *out, const char *format, ...);
extern Object *func_06FE68(Entry *entry, unsigned int key, float *matrix, int flags);
extern int func_036060(Player *player, Object *object, int mode);
extern void func_076268(Thing *thing);
extern void func_076A90(Thing *thing);
extern char *func_10E8A8(int id);
extern Player *func_112478(int index);
extern int func_112590(void);
extern int func_1125D8(void);
extern void func_113998(Player *player, float *matrix);
extern int func_1149F8(int side, Player *player);
extern int func_115C98(Player *player, const char *name);
extern void func_116710(Player *player);

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001A7EA0->count; i++) {
        if (D_001A7EA0->items[i].key == key)
            return &D_001A7EA0->items[i];
    }
    return 0;
}

static inline Object *SpawnKeyed(unsigned int find, unsigned int key, float *matrix, int flags)
{
    Entry *found = FindEntry(find);

    if (found == 0)
        return 0;
    return func_06FE68(found, key, matrix, flags);
}

static inline int IsActive(int level, int bit)
{
    return (1 << bit) & D_001AB810[level][D_001A8228][D_001A822C];
}

static inline Profile *GetProfile(int index)
{
    return &D_001950B8[index];
}

static inline int NextSide(void)
{
    int side;

    if (func_1125D8()) {
        side = D_001A8238++ & 1;
    } else {
        side = 0;
        D_001A8238++;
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
                func_076268(thing);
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
                func_076A90(thing);
            thing = (Thing *)((char *)thing + (thing->extra_62 * 8 + 0x64));
        }
    }
}

int func_112838(void)
{
    unsigned int i;

    if (D_001A8231)
        return 0;
    for (i = 0; i < 2; i++) {
        float matrix[16];
        Player *player = func_112478(i);
        int side = NextSide();
        int skin;
        Object *object;

        skin = GetProfile(i)->skin;
        player->side = side;
        func_113998(player, matrix);
        func_1149F8(player->side, player);
        func_116710(player);
        object = SpawnKeyed(0xC7358C6B, D_001A8248[skin], matrix, 0xFF);
        if (object == 0)
            return 0;
        object->variant = D_001A8288[skin][side];
        func_036060(player, object, 1);
        {
            char name[32];
            NameKeys names = D_001C2AE8;

            sprintf(name, D_001C2AF0, func_10E8A8(names.key[i]));
            func_115C98(player, name);
        }
    }
    D_001A8230 = 1;
    D_001A8231 = 1;
    D_001A8234 = 1;
    if (D_001D8E74)
        D_001A8234 = 2;
    if (func_112590() == 0) {
        int level = D_001C3920 - 16;

        /* FAKEMATCH: reads the index of the round mode and nobody uses the value. The registers of both group loops
         * show one more use of D_001A8228 in front of them; retail holds no instruction of it. That it is a plain
         * read, and its place, are a guess. */
        i = D_001A8228;
        StartFirst(D_001A7EA0->first, D_001A7EA0->first_count, level);
        StartSecond(D_001A7EA0->second, D_001A7EA0->second_count, level);
    }
    return 1;
}
