/* USA LEVEL_01:0x058218. Select a new path from the available path slots. */
typedef struct { float x, y, z, w; } Waypoint;
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[4];
    Waypoint *points;
    float *segment_lengths;
    char pad0C[8];
    unsigned short point_count;
} Path;

typedef struct {
    char pad00[0x18];
    Path *paths[20];
} PathSet;

typedef struct {
    char pad00[0x54];
    PathSet *data;
} PathOwner;

typedef struct {
    Vec3 heading;
    char pad00C[0x14];
    Vec3 direction;
    char pad02C[4];
    Vec3 position;
    char pad03C[0xC4C];
    int segment;
    float fraction;
    float prefix;
    float distance;
    char padC98[0xC];
    PathOwner *owner;
    char padCA8[0x20];
    int selected;
    char padCCC[0x18];
    int orientation;
} RailActor;

extern int func_014F98(Waypoint *nearest, Path *path, const Vec3 *position,
                       int *segment, float *fraction, const Vec3 *direction,
                       float *max_distance_sq);
extern float func_0570C8(Path *path, int n, float sum);

int func_058218(RailActor *actor)
{
    PathSet *set;
    int n, i, selected = -1, segment = -1;
    float fraction = 1000000000.0f;
    float distance_sq = 36.0f;

    if (!actor->owner)
        return 0;
    set = actor->owner->data;
    n = actor->selected < 0 ? 19 : 20;

    for (i = 0; i < n; i++) {
        Path *path = set->paths[i];
        Waypoint nearest;
        int at;
        float along;
        Vec3 delta, tangent;
        float direction = 0.0f;
        float length_sq;

        if (!path || i == actor->selected)
            continue;
        if (!func_014F98(&nearest, path, &actor->position, &at, &along,
                         &actor->direction, &distance_sq))
            continue;
        delta.x = nearest.x - actor->position.x;
        delta.y = nearest.y - actor->position.y;
        delta.z = nearest.z - actor->position.z;
        if (actor->orientation == 2)
            direction = -(delta.x * actor->heading.x + delta.y * actor->heading.y +
                          delta.z * actor->heading.z);
        else if (actor->orientation == 1)
            direction = delta.x * actor->heading.x + delta.y * actor->heading.y +
                        delta.z * actor->heading.z;
        if (!(0.0f < direction) || at == path->point_count - 1)
            continue;

        tangent.x = path->points[at + 1].x - path->points[at].x;
        tangent.y = path->points[at + 1].y - path->points[at].y;
        tangent.z = path->points[at + 1].z - path->points[at].z;
        if (tangent.x * actor->direction.x + tangent.y * actor->direction.y +
            tangent.z * actor->direction.z <= 0.0f)
            continue;
        length_sq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (length_sq < distance_sq) {
            distance_sq = length_sq;
            segment = at;
            fraction = along;
            selected = i;
        }
    }

    if (selected < 0)
        return 0;
    actor->fraction = fraction;
    actor->segment = segment;
    actor->selected = selected;
    actor->prefix = func_0570C8(set->paths[selected], segment, 0.0f);
    actor->distance = actor->prefix + actor->fraction;
    return 1;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 692 of 704 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Confirm the last collision test pointer's read/write contract and the lifetime of the camera path candidate aggregate.
 */
