/* USA LEVEL_04.REL body at 0x1A44F0. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 652 of 660 bytes, 164 differing words.
 * First differing word at +0x0 in the representative placement.
 * Recover the table element types and creation/lookup control flow.
 */
typedef struct {
    float m[16];
} Mat;

typedef struct Object {
    Mat matrix;
    char unknown_40[0x28];
    unsigned int color;
} Object;

typedef struct Voice Voice;

typedef struct {
    float time;
    Object *link;
    Voice *voice;
} Timer;

typedef struct {
    float x, y, z, height;
} Scale;

typedef struct {
    char unknown_00[0x24];
    unsigned int kind;
    char unknown_28[0x1C];
} SpawnEntry;

typedef struct {
    char unknown_00[0x34];
    SpawnEntry *entries;
    unsigned int entryCount;
} SpawnTable;

typedef struct {
    char unknown_00[0x14];
    float pitch, relative, volume, range;
} Sound;

typedef struct {
    char unknown_00[0xC];
    Sound *sound;
} SoundState;

extern SpawnTable *D_002201B0;
extern SoundState D_003AFF58;
extern Object *func_07F9D0(SpawnEntry *entry, unsigned int kind, const void *transform, int limit);
extern void func_085C30(void *owner, int paused, int unused);
extern void func_1352C0(int unused, Mat *m, float x, float y, float z);
extern void func_083E30(Object *owner, int sound, Voice **voice, int loop, int c4,
                       int b1, unsigned char priority, int b0, float pitch,
                       float relative, float volume, float range);

int func_1A44F0(Object *object, Timer *timer, const Scale *scale)
{
    SpawnEntry *entry = 0;
    SpawnTable *table;
    unsigned int i;
    float factor;
    float x, y, z;
    Object *link;
    Sound *sound;

    if (0.0f < timer->time)
        return 0;

    object->color = 0xFFFF7F7F;
    timer->time = 1.0f;
    table = D_002201B0;
    for (i = 0; i < table->entryCount; ++i) {
        if (table->entries[i].kind == 0x69657FF4) {
            entry = &table->entries[i];
            break;
        }
    }
    timer->link = entry ? func_07F9D0(entry, 0x720FC33F, object, 0xFF) : 0;
    func_085C30(object, 1, 0);

    if (0.9f < timer->time)
        factor = 1.0f - (timer->time - 0.9f) / (1.0f - 0.9f);
    else
        factor = (timer->time / 0.9f) * 0.7f + 0.3f;

    x = scale->x * factor;
    y = scale->y * factor;
    z = scale->z * factor;
    link = timer->link;
    link->matrix = object->matrix;
    func_1352C0(0, &link->matrix, x, y, z);
    link->matrix.m[13] += scale->height;
    sound = D_003AFF58.sound;
    if (sound != 0) {
        func_083E30(object, (int)sound, &timer->voice, 0, 0, 0, 0, 1,
                     sound->pitch, sound->relative, sound->volume, sound->range);
    }
    return 1;
}
