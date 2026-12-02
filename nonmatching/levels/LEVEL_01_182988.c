/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x182988. 1436 of 1452 bytes, first differing word at +0x0. Reopen with the oriented query aggregate and the two-region scan compiled in their retail layout. */
typedef struct {
    char pad00[0x28];
    float height;
    char pad2C[8];
} Slot;

typedef struct {
    char pad00[4];
    Slot *slots;
    char pad08[0x34];
    unsigned char offset_enabled;
    char pad3D[2];
    unsigned char mode;
} Model;

typedef struct {
    char pad00[0x10];
    float axis[3];
    char pad1C[0x14];
    float pos[3];
    char pad3C[4];
    Model *model;
    unsigned char model_index;
} Obj;

typedef struct {
    char pad00[4];
    Obj *object;
} RegionEntry;

typedef struct {
    char data[0x68];
} Region;

extern Region D_0022F6F8[2];
extern RegionEntry **D_0022F7C8;
extern void func_11B618(float *low, float *high, float *center, float *extents,
                        float *x, float *y, float *z);
extern int func_095AA0(RegionEntry **dst, Region *region, float *low,
                       float *high, int include, int required);
extern void *memset(void *out, int value, unsigned int length);
extern float sqrtf(float x);
extern float asinf(float x);

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ void AddOffset(float *out, Obj *object)
{
    float height = object->model->slots[object->model_index].height;
    out[0] += object->axis[0] * height;
    out[1] += object->axis[1] * height;
    out[2] += object->axis[2] * height;
}

int func_182988(float *out, Obj *origin, float (*axis)[3], float *cone,
                float range, float yaw, float pitch)
{
    float center[3];
    float low[3], high[3], extents[3], sizes[3];
    float horizontal = cone[1], vertical = cone[2], width = cone[0];
    float max_distance = range * range;
    RegionEntry **cursor, **end;
    Region *region;
    Obj *best = 0;
    float best_score = 1.0e30f;

    center[0] = origin->pos[0];
    center[1] = origin->pos[1];
    center[2] = origin->pos[2];
    memset(sizes, 0, sizeof(sizes));
    sizes[0] = width * range;
    sizes[1] = vertical * range;
    sizes[2] = range;
    extents[0] = sizes[0];
    extents[1] = sizes[1];
    extents[2] = sizes[2];
    func_11B618(low, high, center, extents, axis[0], axis[1], axis[2]);

    cursor = D_0022F7C8;
    for (region = D_0022F6F8; region < D_0022F6F8 + 2; ++region)
        cursor += func_095AA0(cursor, region, low, high, 0xD69, 0x901);
    end = cursor;
    for (cursor = D_0022F7C8; cursor != end; ++cursor) {
        Obj *object = (*cursor)->object;
        float delta[3], dir[3];
        float distance, inverse, dot, a, b, score;

        if (object->model->mode != 1)
            continue;
        delta[0] = object->pos[0] - origin->pos[0];
        delta[1] = object->pos[1] - origin->pos[1];
        delta[2] = object->pos[2] - origin->pos[2];
        if (object->model->offset_enabled)
            AddOffset(delta, object);
        distance = Dot3(delta, delta);
        if (distance < 4.0f || max_distance < distance)
            continue;
        distance = sqrtf(distance);
        inverse = 1.0f / distance;
        dir[0] = delta[0] * inverse;
        dir[1] = delta[1] * inverse;
        dir[2] = delta[2] * inverse;

        dot = Dot3(dir, axis[1]);
        if (vertical < __builtin_fabsf(dot) || Dot3(dir, axis[2]) < horizontal
            || 0.34202015f < __builtin_fabsf(Dot3(dir, origin->axis)))
            continue;
        a = asinf(Dot3(dir, axis[0]));
        if (a < 0.0f && yaw < 0.0f) {
            float offset = a - yaw;
            a = (offset - __builtin_fabsf(offset)) * 0.5f;
        } else if (0.0f < a && 0.0f < yaw) {
            float offset = a - yaw;
            a = (offset + __builtin_fabsf(offset)) * 0.5f;
        }
        b = asinf(dot);
        if (b < 0.0f && pitch < 0.0f) {
            float offset = b - pitch;
            b = (offset - __builtin_fabsf(offset)) * 0.5f;
        } else if (0.0f < b && __builtin_fabsf(a) < pitch) {
            float offset = b - pitch;
            b = (offset + __builtin_fabsf(offset)) * 0.5f;
        }
        score = __builtin_fabsf(a) * 10.0f + __builtin_fabsf(b) * 5.0f + distance * 0.5f;
        if (!(best_score < score)) {
            best_score = score;
            best = object;
        }
    }
    if (best == 0)
        return 0;

    out[0] = best->pos[0];
    out[1] = best->pos[1];
    out[2] = best->pos[2];
    if (best->model->offset_enabled)
        AddOffset(out, best);
    return 1;
}
