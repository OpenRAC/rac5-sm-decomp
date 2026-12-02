/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x197490. 1052 of 1068 bytes, first differing word at +0x0. Reopen with a source form for the retail basis and attachment branch scheduling. */
typedef struct { float x, y, z; } Vec3;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct { Vec4 r[4]; } Transform;
typedef struct { Vec3 r[4]; } PackedTransform;
typedef struct Obj Obj;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} AttachmentAsset;

typedef struct {
    char pad00[0x68];
    unsigned int flags;
} ItemAsset;

typedef struct {
    char pad00[0x0C];
    ItemAsset *asset;
} ItemData;

typedef struct {
    char pad00[4];
    ItemData *data;
    char pad08[0x2C];
} ModelSlot;

typedef struct {
    char pad00[4];
    ModelSlot *slots;
    char pad08[8];
    AttachmentAsset *attachment;
} Model;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

extern Table *D_00206D90;
extern Vec3 D_00217E88;
extern Obj *func_07C558(Entry *entry, unsigned int key, Transform *m, int flags);
extern void func_123BA8(Vec3 *dst, Vec4 *source);
extern void func_126890(Transform *dst, Transform *source, int a2);
extern void func_128118(float *out, float *a, float *b);
extern int rand(void);
extern float sqrtf(float x);

static __inline__ void Cross(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(Vec4 *v)
{
    float d2 = LengthSquared(v);
    if (!(d2 < 2.3841858e-7f)) {
        float inv = 1.0f / sqrtf(d2);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ Entry *FindEntry(unsigned int key)
{
    Table *table = D_00206D90;
    unsigned int i;

    for (i = 0; i < table->count; ++i) {
        Entry *entry = &table->entries[i];
        if (entry->key == key)
            return entry;
    }
    return 0;
}

static __inline__ void SetBasis(Transform *m, const Vec3 *forward, const Vec3 *position)
{
    Vec3 right;
    m->r[2].x = forward->x;
    m->r[2].y = forward->y;
    m->r[2].z = forward->z;
    Cross(&m->r[0], &D_00217E88, forward);
    Normalize(&m->r[0]);
    right.x = m->r[0].x;
    right.y = m->r[0].y;
    right.z = m->r[0].z;
    Cross(&m->r[1], forward, &right);
    m->r[0].w = 0.0f;
    m->r[1].w = 0.0f;
    m->r[2].w = 0.0f;
    m->r[3].x = position->x;
    m->r[3].y = position->y;
    m->r[3].z = position->z;
    m->r[3].w = 1.0f;
}

typedef struct {
    float scale;
    Obj *attachment;
    PackedTransform attachment_basis;
    PackedTransform relative_basis;
} State;

struct Obj {
    Transform transform;
    Model *model;
    unsigned char model_index;
    char pad45[0x13];
    State *state;
    char pad5C[0x1C];
    unsigned char color[2];
};

extern Vec3 D_00217EA8;

Obj *func_197490(Vec3 *position, Vec3 *direction, Obj *attachment)
{
    const unsigned int key = 0x3448A16Bu;
    Vec4 cross;
    Vec3 forward;
    Transform transform;
    Entry *entry;
    Obj *object;
    State *state;

    Cross(&cross, &D_00217EA8, direction);
    forward.x = cross.x;
    forward.y = cross.y;
    forward.z = cross.z;
    SetBasis(&transform, &forward, position);

    entry = FindEntry(key);
    if (entry == 0)
        return 0;
    object = func_07C558(entry, key, &transform, 255);
    if (object == 0)
        return 0;

    state = object->state;
    object->model->slots[object->model_index].data->asset->flags |= 0x40;
    object->color[0] = (unsigned char)(rand() % 255);
    object->color[1] = (unsigned char)(rand() % 255);
    state->scale = 0.1f;
    object->transform.r[0].x = 0.1f;
    object->transform.r[1].y = state->scale;
    object->transform.r[2].z = state->scale;

    if (attachment != 0 && (attachment->model->attachment->flags & 8) != 0
        && __builtin_fabsf(LengthSquared(&attachment->transform.r[0]) - 1.0f) <= 0.00001f
        && __builtin_fabsf(LengthSquared(&attachment->transform.r[1]) - 1.0f) <= 0.00001f
        && __builtin_fabsf(LengthSquared(&attachment->transform.r[2]) - 1.0f) <= 0.00001f) {
        Transform inverse;
        state->attachment = attachment;
        func_123BA8(state->attachment_basis.r, attachment->transform.r);
        func_126890(&inverse, &state->attachment->transform, 0);
        func_128118((float *)&state->relative_basis, (float *)&object->transform, (float *)&inverse);
    } else {
        state->attachment = 0;
    }
    return object;
}
