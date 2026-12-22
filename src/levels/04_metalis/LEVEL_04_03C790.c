/* RAC5 role
 * Symbol: func_03C790
 * Name: PLAYER_AttachToStart
 * Kind: descriptive
 * Subsystem: Player / Setup
 * Confidence: medium
 * Behavior: Stores the player in D_0020DAA4 and creates the missing helipack
 *   and wrench objects from the class table by the hash of their names,
 *   starting the animation of the wrench variant if there is one. When a saved
 *   start with flag 1 exists it moves the player to the matrix of the start
 *   object, resets the camera to it, snaps the player to the ground and sets
 *   the state to 0x21. Last it stores the player in the data of each
 *   attachment.
 * Evidence: The key arguments are hashes of the strings D_00227810,
 *   D_00227818 and D_00227838 by func_11A9B0, func_07F9D0 creates an object
 *   from a class entry, func_018C98 returns the saved start and its flags, and
 *   the callees at 003170, 003380 and 0038B8 set the position and direction of
 *   the camera. The slot names wrench, weapon and helipack are taken from the
 *   earlier candidate and are not proven.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x03C790; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x03C790 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    unsigned char pad_00[0x24];
    unsigned int key;
    unsigned char pad_28[0x1C];
} ClassEntry;

typedef struct {
    unsigned char pad_00[0x34];
    ClassEntry *entries;
    unsigned int count;
} LevelAssets;

typedef struct {
    unsigned char pad_00[0x1C];
    unsigned int *animations;
    unsigned char pad_20[0x11];
    unsigned char animation;
    unsigned char pad_32[2];
} Variant;

typedef struct {
    int field_00;
    Variant *variants;
} ActorClass;

typedef struct Player Player;

typedef struct {
    Player *player;
} ActorData;

typedef struct {
    Matrix matrix;
    ActorClass *actor_class;
    unsigned char variant;
    unsigned char pad_45[0x13];
    ActorData *data;
    unsigned char pad_5C[8];
    int flags;
} Actor;

struct Player {
    Matrix matrix;
    unsigned char pad_40[0xC0];
    unsigned short state;
    unsigned char pad_102[0xFE];
    Vec4 facing;
    Vec4 target_facing;
    unsigned char pad_220[0xBC];
    float ground_height;
    float floor_height;
    unsigned char pad_2E4[0x2B8];
    Actor *start;
    int field_5A0;
    Actor *wrench;
    Actor *weapon;
    Actor *helipack;
    int field_5B0;
    Actor *body;
    unsigned char pad_5B8[0x584];
    float snapshot[11];
};

extern LevelAssets *D_002201B0;
extern Player *D_0020DAA4[1];
extern Matrix D_00231740;
extern char D_00227810[];
extern char D_00227818[];
extern char D_00227838[];

extern unsigned int func_11A9B0(const char *name);
extern Actor *func_07F9D0(ClassEntry *entry, unsigned int key, const Matrix *matrix, int alpha);
extern void func_136598(char *player, unsigned int *wad, unsigned int index);
extern int func_018C98(Matrix *view, Matrix *start, unsigned short *flags, unsigned char *index);
extern void func_03D800(void *player);
extern void func_003778(int mode, float value, int priority);
extern void func_0037A0(int mode, float value, int priority);
extern void func_0037D0(int mode, float value, int priority);
extern void func_0037F8(int mode, float value, int priority);
extern void func_002F78(float rate, Vec4 *position, int snap);
extern void func_003188(Vec4 *direction);
extern void func_0036C0(Vec4 *direction, int mode, int priority, float value);
extern void func_02A330(float *snapshot, Player *player);
extern int func_04B648(float up, float down, Player *player, float *height, int normal, int *surface, int flags);
extern int func_064C60(char *player);

static inline ClassEntry *FindClass(LevelAssets *assets, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < assets->count; i++) {
        if (assets->entries[i].key == key)
            return &assets->entries[i];
    }
    return 0;
}

static inline Actor *CreateActor(unsigned int class_key, unsigned int key, const Matrix *matrix)
{
    ClassEntry *entry = FindClass(D_002201B0, class_key);

    if (entry == 0)
        return 0;
    return func_07F9D0(entry, key, matrix, 0xFF);
}

static inline void Copy3(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void LinkPlayer(Actor *actor, Player *player)
{
    if (actor != 0)
        actor->data->player = player;
}

int func_03C790(Player *player, Actor *start)
{
    unsigned short flags;

    player->body = start;
    D_0020DAA4[0] = player;
    if (player->helipack == 0)
        player->helipack = CreateActor(func_11A9B0(D_00227838), func_11A9B0(D_00227838), &D_00231740);
    if (player->wrench == 0)
        player->wrench = CreateActor(func_11A9B0(D_00227810), func_11A9B0(D_00227818), &D_00231740);
    if (player->wrench != 0) {
        Variant *variant = &player->wrench->actor_class->variants[player->wrench->variant];

        if (variant->animation < 0xFF && variant->animations != 0)
            func_136598((char *)player, variant->animations - 2, variant->animation);
    }
    start->flags |= 0x20;
    if (func_018C98(0, &start->matrix, &flags, 0) && (flags & 1)) {
        func_03D800(player);
        func_003778(0, 1.0f, 3);
        func_0037A0(0, 1.0f, 3);
        func_0037D0(0, 1.0f, 3);
        func_0037F8(0, 1.0f, 3);
        func_002F78(0.0f, &start->matrix.row[3], 1);
        func_003188(&start->matrix.row[2]);
        func_0036C0(&start->matrix.row[2], 0, 3, 1.0f);
        Copy3(&player->matrix.row[3], &start->matrix.row[3]);
        func_02A330(player->snapshot, player);
        func_04B648(10.0f, 0.2f, player, &player->matrix.row[3].y, 0, 0, 0);
        player->start = start;
        player->ground_height = player->matrix.row[3].y;
        player->floor_height = player->matrix.row[3].y;
        player->matrix = start->matrix;
        Copy4(&player->facing, &player->matrix.row[2]);
        Copy4(&player->target_facing, &player->matrix.row[2]);
        start->flags &= ~0x20;
        func_064C60((char *)player);
        player->state = 0x21;
    }
    LinkPlayer(player->body, player);
    LinkPlayer(player->helipack, player);
    LinkPlayer(player->wrench, player);
    LinkPlayer(player->weapon, player);
    return 1;
}
