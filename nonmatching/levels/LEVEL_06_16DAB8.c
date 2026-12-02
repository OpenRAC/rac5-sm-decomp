/* USA LEVEL_06 0x16DAB8, pinned with gnu-ee-trial.
 * Linked body 1316/1360 bytes, 332 differing words.
 * First differing word at +0x4.
 * Recover the collision result aggregates and float live ranges around the two segment calls.
 */

/* Tries a side of the object, then retries the opposite side once if blocked. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Dst;

typedef struct {
    Vec3 a, b, d;
} Seg;

typedef struct {
    char unknown[4];
    Vec3 *position;
} Anchor;

typedef struct {
    float selected_x;
    float selected_z;
    char unknown[0x34];
    Anchor *anchor;
    char unknown_40[0xc];
    char *volume;
} Placement;

typedef struct {
    char unknown[0xc];
    unsigned short flags;
} Info;

typedef struct {
    char unknown[0x30];
    Vec3 position;
    char unknown_3c[0x18];
    Placement *placement;
    Info *info;
} Object;

typedef struct {
    char unknown[0x10];
    void *target;
    int type;
    char unknown_18[8];
} Hit;

extern Vec3 D_00206D08;
extern void func_018B30(Dst *);
extern void func_110B58(Vec3 *, Vec3 *, Seg *);
extern int func_01F4E0(float, float *, Hit *, Vec3 *, Vec3 *, int, int, int);
extern int func_02ED10(Placement *, float *, int);
extern int func_07D9A0(char *, float *);
extern int rand(void);
extern float sqrtf(float);

int func_16DAB8(Object *object, int side)
{
    Placement *placement = object->placement;
    Info *info = object->info;
    Dst camera;
    Vec3 origin;
    Vec3 delta;
    Vec3 offset;
    Vec3 direction;
    Seg segment;
    Hit hit;
    float hit_distance[4];
    float length_squared;
    float inverse;
    float length;
    float radius;
    int positive;

    func_018B30(&camera);
    if (placement->anchor)
        origin = *placement->anchor->position;
    else
        origin = object->position;

    delta.x = camera.x - origin.x;
    delta.y = camera.y - origin.y;
    delta.z = camera.z - origin.z;
    if (side == 0)
        positive = (rand() >> 30) != 0;
    else
        positive = side == 1;

    offset.x = delta.y * D_00206D08.z - delta.z * D_00206D08.y;
    offset.y = 0.0f;
    offset.z = delta.x * D_00206D08.y - delta.y * D_00206D08.x;
    if (!positive) {
        offset.x = -offset.x;
        offset.z = -offset.z;
    }

    radius = (float)rand() * 4.656612873e-10f * 3.0f + 5.0f;
    length_squared = offset.x * offset.x + offset.z * offset.z;
    if (!(length_squared < 2.384185791e-7f)) {
        float scale = radius / sqrtf(length_squared);
        offset.x = scale * offset.x;
        offset.z = scale * offset.z;
    }
    offset.x = origin.x + offset.x;
    offset.y = origin.y + offset.y;
    offset.z = origin.z + offset.z;
    func_110B58(&object->position, &offset, &segment);

    segment.d.y = 0.0f;
    direction = segment.d;
    segment.a.y = segment.b.y + 0.5f;
    segment.b.y = segment.a.y;
    length = sqrtf(segment.d.x * segment.d.x + segment.d.y + segment.d.z * segment.d.z);
    inverse = 1.0f / length;
    direction.z *= inverse;
    direction.x *= inverse;
    direction.y *= inverse;
    info->flags |= 8;
    if (func_01F4E0(length, hit_distance, &hit, &segment.a, &direction, 0x828, 0, 0)) {
        float clearance = hit_distance[0] - 1.5f;
        if (clearance > 5.0f)
            goto blocked;
        length_squared = segment.d.x * segment.d.x + segment.d.z * segment.d.z;
        if (!(length_squared < 2.384185791e-7f)) {
            float scale = clearance / sqrtf(length_squared);
            segment.d.x = scale * segment.d.x;
            segment.d.z = scale * segment.d.z;
        }
        segment.b.x = segment.a.x + segment.d.x;
        segment.b.y = segment.a.y + segment.d.y;
        segment.b.z = segment.a.z + segment.d.z;
    }

    segment.d.x = segment.b.x - camera.x;
    segment.d.y = 0.0f;
    segment.d.z = segment.b.z - camera.z;
    segment.a.x = camera.x;
    segment.a.y = camera.y + 0.5f;
    segment.a.z = camera.z;
    length = sqrtf(segment.d.x * segment.d.x + segment.d.y + segment.d.z * segment.d.z);
    inverse = 1.0f / length;
    /* The second probe rescales the direction left by the first probe. */
    direction.z *= inverse;
    direction.x *= inverse;
    direction.y *= inverse;
    if (!func_01F4E0(length, hit_distance, &hit, &segment.a, &direction, 0x828, 0, 0)) {
        info->flags &= ~8U;
        func_02ED10(placement, &segment.b.x, 0);
        if (placement->volume)
            func_07D9A0(placement->volume, &segment.b.x);
        placement->selected_x = segment.b.x;
        placement->selected_z = segment.b.z;
        return 1;
    }

blocked:
    if (side == 0)
        return func_16DAB8(object, positive ? 2 : 1);
    return 0;
}
