/* USA LEVEL_04.REL body at 0x1D6698. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 472 of 524 bytes, 127 differing words.
 * First differing word at +0x4 in the representative placement.
 * Recover the displacement and sound argument lifetimes around the final call.
 */
typedef struct Object Object;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown_00[8];
    Vec2 direction;
    float scale;
    float radius;
} Query;

typedef struct {
    char unknown_00[4];
    void (*respond)(Object *target, int flags, Vec2 *adjustment, Vec2 *position, int mode);
} EntryOps;

typedef struct {
    Object *target;
    EntryOps *ops;
} Entry;

struct Object {
    char unknown_00[0x30];
    Vec3 position;
    char unknown_3c[0x1c];
    Entry *entries;
};

struct GDE_Sound;
struct SND_Positional;

extern struct GDE_Sound *D_0022270C;
extern unsigned int D_0020D138;
extern void SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
    struct GDE_Sound *sound, const Vec3 *point, float fraction,
    struct SND_Positional **voice, unsigned int flags);

static __inline__ float Dot2(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

void func_1D6698(Object *object, const Query *queries, int index, const Vec2 *normal, int sound)
{
    const Query *query = &queries[index];
    Entry *entry = &object->entries[index];
    Vec2 center;
    Vec2 adjust;
    Vec2 pos;
    float away;
    float component;
    float selected;
    Object *target;

    center.x = query->direction.x * query->scale;
    center.z = query->direction.z * query->scale;
    component = Dot2(&query->direction, normal);
    away = -Dot2(&center, normal);
    selected = 0.0f < away ? away : 0.0f;
    adjust.x = selected * normal->x;
    adjust.z = selected * normal->z;
    if (component < 0.0f) {
        float scale = component * 0.75f;
        adjust.x += (adjust.x + center.x) * scale;
        adjust.z += (adjust.z + center.z) * scale;
    }
    if (0.0f < away) {
        float scale = away * 0.25f;
        adjust.x += normal->x * scale;
        adjust.z += normal->z * scale;
    }

    target = entry->target;
    pos.x = target->position.x + normal->x * -query->radius;
    pos.z = target->position.z + normal->z * -query->radius;
    entry->ops->respond(target, 0, &adjust, &pos, 0);
    if (sound && 0.06666667f <= away) {
        Vec3 point;
        point.x = pos.x;
        point.y = target->position.y;
        point.z = pos.z;
        if (D_0022270C != 0)
            SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
                D_0022270C, &point, 0.0f, 0, D_0020D138);
    }
}
