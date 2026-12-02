/* LEVEL_02 0x03FBF8. Assigns the player's associated objects and
   updates the player's transform when the saved state is active.
   The pinned link gives 1072 bytes for a 1068-byte body, with 249
   differing words from +8 here and 252 in LEVEL_04. Reopen with the
   original class lookup form and per-module symbol bindings. */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
    int third_word;
} VectorRecord;

typedef union {
    struct {
        Vec3 xyz;
        float w;
    } components;
    VectorRecord record;
    float values[4];
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    char reserved[0x24];
    unsigned int key;
    char reserved_28[0x1c];
} ClassEntry;

typedef struct {
    char reserved[0x34];
    ClassEntry *entries;
    unsigned int count;
} LevelAssets;

typedef struct {
    char reserved[0x1c];
    unsigned int *animation_table;
    char reserved_20[0x11];
    unsigned char animation_index;
    char reserved_32[2];
} ObjectEntry;

typedef struct {
    char reserved[4];
    ObjectEntry *entries;
} ObjectClass;

typedef struct Player Player;

typedef struct {
    Player *player;
} ObjectData;

typedef struct {
    Matrix matrix;
    ObjectClass *object_class;
    unsigned char entry_index;
    char reserved_45[0x13];
    ObjectData *data;
    char reserved_5c[8];
    unsigned int flags;
} LevelObject;

struct Player {
    Matrix matrix;
    char reserved_40[0xc0];
    unsigned short field_100;
    char reserved_102[0xfe];
    Vec4 direction_200;
    Vec4 direction_210;
    char reserved_220[0xbc];
    float height_2dc;
    float height_2e0;
    char reserved_2e4[0x2b8];
    LevelObject *object;
    char reserved_5a0[4];
    LevelObject *wrench;
    LevelObject *attachment_5a8;
    LevelObject *helipack;
    char reserved_5b0[4];
    LevelObject *attachment_5b4;
    char reserved_5b8[0x584];
    float snapshot[11];
};

extern LevelAssets *D_0021BD50;
extern Player *D_002095A4;
extern const Matrix D_0022CD40;
extern const char D_00222E10[];
extern const char D_00222E18[];
extern const char D_00222E38[];

extern unsigned int func_115790(const char *);
extern LevelObject *func_082E40(ClassEntry *, unsigned int, const Matrix *, int);
extern void func_1304C8(char *, unsigned int *, unsigned int);
extern int func_0199C0(Matrix *, Matrix *, unsigned short *, unsigned char *);
extern void func_040D18(void *);
extern void func_003970(int, float, int);
extern void func_003998(int, float, int);
extern void func_0039C8(int, float, int);
extern void func_0039F0(int, int, float);
extern void func_003170(float, Vec3 *, int);
extern void func_003380(VectorRecord *);
extern void func_0038B8(float *, int, int, float);
extern void func_02B050(float *, Player *);
extern int func_04EBB0(float, float, Player *, float *, int, int *, int);
extern int func_0681C8(char *);

static __inline__ ClassEntry *find_class(unsigned int key)
{
    LevelAssets *assets = D_0021BD50;
    unsigned int index;

    for (index = 0; index < assets->count; ++index) {
        if (assets->entries[index].key == key)
            return &assets->entries[index];
    }
    return 0;
}

static __inline__ void copy_direction(Vec4 *out, const Vec4 *in)
{
    out->values[0] = in->values[0];
    out->values[1] = in->values[1];
    out->values[2] = in->values[2];
    out->values[3] = in->values[3];
}

int func_03FBF8(Player *player, LevelObject *object)
{
    unsigned short state;

    player->attachment_5b4 = object;
    D_002095A4 = player;
    if (!player->helipack) {
        unsigned int class_key = func_115790(D_00222E38);
        unsigned int object_key = func_115790(D_00222E38);
        ClassEntry *entry = find_class(class_key);
        player->helipack = entry ? func_082E40(entry, object_key, &D_0022CD40, 0xff) : 0;
    }
    if (!player->wrench) {
        unsigned int class_key = func_115790(D_00222E10);
        unsigned int object_key = func_115790(D_00222E18);
        ClassEntry *entry = find_class(class_key);
        LevelObject *wrench = entry ? func_082E40(entry, object_key, &D_0022CD40, 0xff) : 0;

        player->wrench = wrench;
        if (wrench) {
            ObjectEntry *item = &wrench->object_class->entries[wrench->entry_index];
            if (item->animation_index != 0xff && item->animation_table)
                func_1304C8((char *)player, item->animation_table - 2,
                             item->animation_index);
        }
    }

    object->flags |= 0x20;
    if (func_0199C0(0, &object->matrix, &state, 0) && (state & 1)) {
        func_040D18(player);
        func_003970(0, 1.0f, 3);
        func_003998(0, 1.0f, 3);
        func_0039C8(0, 1.0f, 3);
        func_0039F0(0, 3, 1.0f);
        func_003170(0.0f, &object->matrix.row[3].components.xyz, 1);
        func_003380(&object->matrix.row[2].record);
        func_0038B8(object->matrix.row[2].values, 0, 3, 1.0f);

        player->matrix.row[3].components.xyz.x = object->matrix.row[3].components.xyz.x;
        player->matrix.row[3].components.xyz.y = object->matrix.row[3].components.xyz.y;
        player->matrix.row[3].components.xyz.z = object->matrix.row[3].components.xyz.z;
        func_02B050(player->snapshot, player);
        func_04EBB0(10.0f, 0.2f, player, &player->matrix.row[3].components.xyz.y, 0, 0, 0);
        player->object = object;
        player->height_2e0 = player->matrix.row[3].components.xyz.y;
        player->height_2dc = player->matrix.row[3].components.xyz.y;
        player->matrix = object->matrix;
        copy_direction(&player->direction_200, &player->matrix.row[2]);
        copy_direction(&player->direction_210, &player->matrix.row[2]);
        object->flags &= ~0x20u;
        func_0681C8((char *)player);
        player->field_100 = 0x21;
    }

    if (player->attachment_5b4)
        player->attachment_5b4->data->player = player;
    if (player->helipack)
        player->helipack->data->player = player;
    if (player->wrench)
        player->wrench->data->player = player;
    if (player->attachment_5a8)
        player->attachment_5a8->data->player = player;
    return 1;
}
