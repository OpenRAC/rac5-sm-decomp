/* USA LEVEL_01:0x056F10. Build the grind rail pickup table from its class. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } RailPoint;

typedef struct {
    char pad00[4];
    RailPoint *points;
    char pad08[0xC];
    unsigned short count;
} RailPath;

typedef struct {
    char pad00[0x10];
    RailPath *path;
} RailProperties;

typedef struct Spawn Spawn;

struct Spawn {
    char pad00[0x54];
    RailProperties *rail;
    char pad58[0x28];
};

typedef struct {
    char pad00[0xC];
    Spawn *spawns;
    char pad10[0x14];
    unsigned int signature;
    char pad28[8];
    unsigned int spawn_count;
    char pad34[0x10];
} SpawnClass;

typedef struct {
    char pad00[0x34];
    SpawnClass *classes;
    unsigned int count;
} LevelData;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    Spawn *spawn;
} RailEntry;

extern LevelData *D_00206D90;
extern int D_001F482C;
extern RailEntry *D_001F4830;
extern const char D_0020E858[];
extern const Vec3 D_0020E928;
extern void *func_10F7A0(unsigned int bytes, int kind, const char *file, unsigned int line);
extern int func_056DE8(float *out, RailPath *path, int point, float threshold);
extern void func_127598(Vec3 *a, Vec3 *b, const Vec3 *direction);
extern void func_126078(float *out, float *matrix, float x, float y, float z);

void func_056F10(void)
{
    LevelData *level = D_00206D90;
    SpawnClass *rail = 0;
    SpawnClass *type = level->classes;
    unsigned int i;
    Spawn *spawn, *end;
    RailEntry *entries, *entry;

    D_001F482C = 0;
    for (i = 0; i < level->count; i++, type++) {
        if (type->signature == 0x4d4e4415U) {
            rail = type;
            break;
        }
    }
    if (!rail)
        return;

    entries = func_10F7A0(rail->spawn_count * sizeof(*entries), 0, D_0020E858, 378);
    end = rail->spawns + rail->spawn_count;
    entry = entries;
    for (spawn = rail->spawns; spawn != end; spawn++) {
        RailPath *path = spawn->rail->path;
        Vec3 direction;

        if (path && func_056DE8(&direction.x, path, 0, 0.015625f)) {
            func_127598(&entry->right, &entry->up, &direction);
            entry->forward.x = direction.x;
            entry->forward.y = direction.y;
            entry->forward.z = direction.z;
            entry->position = path->points->xyz;
            func_126078(&entry->position.x, &entry->right.x, 0.0f, D_0020E928.y, D_0020E928.z);
            entry->spawn = spawn;
            entry++;
        }
    }
    D_001F4830 = entries;
    D_001F482C = entry - entries;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 444 of 436 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Recover the loop state kept across the basis and point-transform calls and compare it with the original entry stores.
 */
