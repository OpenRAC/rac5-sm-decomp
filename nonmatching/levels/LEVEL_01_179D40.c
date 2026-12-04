/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x179D40. 1024 of 1064 bytes on sdk991111, first differing word at +0x0. Reopen with the retail four-row temporary and attachment validation schedule. */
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
    char pad00[4];
    char pad04[0x0C];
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
    void *link;
    char pad04[0x20];
    Obj *attachment;
    PackedTransform attachment_basis;
    PackedTransform relative_basis;
} State;

struct Obj {
    Transform transform;
    Model *model;
    char pad44[0x14];
    State *state;
};

typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float params[4];
} Sound;

extern float cosf(float x);
extern float sinf(float x);
extern unsigned int func_024238(unsigned int index);
extern void func_0809D0(Obj *object, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);

Obj *func_179D40(void *link, Vec3 *position, Obj *attachment)
{
    unsigned int key = (rand() >> 30) == 0 ? 0xD65CC638u : 0x4F559782u;
    float turn = (float)rand() * 4.656612873077393e-10f;
    float angle = (turn + turn) * 3.1415927f;
    Vec3 forward;
    Transform transform;
    Entry *entry;
    Obj *object;
    State *state;
    Sound *sound;

    forward.x = cosf(angle);
    forward.y = 0.0f;
    forward.z = sinf(angle);
    SetBasis(&transform, &forward, position);

    entry = FindEntry(0x850FA0B4u);
    if (entry == 0)
        return 0;
    object = func_07C558(entry, key, &transform, 255);
    if (object == 0)
        return 0;

    state = object->state;
    state->link = link;
    sound = (Sound *)func_024238(7);
    if (sound != 0) {
        func_0809D0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->params[0], sound->params[1], sound->params[2], sound->params[3]);
    }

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
