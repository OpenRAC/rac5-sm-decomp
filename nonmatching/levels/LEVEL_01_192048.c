/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x192048. 1136 of 1188 bytes, first differing word at +0x0. Reopen with independent regional bindings and the relative-transform stack schedule. */
typedef struct { float x, y, z; } Vec3;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct { Vec4 rows[4]; } Matrix;
typedef struct Obj Obj;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} AttachmentAsset;

typedef struct {
    char pad00[0x0C];
    void *part0C;
    void *part10;
    void *part14;
    char pad18[0x1C];
} ModelSlot;

typedef struct {
    char pad00[4];
    ModelSlot *slots;
    char pad08[8];
    AttachmentAsset *attachment;
    char pad14[0x2B];
    unsigned char mode;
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

typedef struct Node Node;
struct Node {
    Node *next;
    char pad04[0x0A];
    unsigned char kind;
    unsigned char far;
    Obj *object;
    Node **previous_link;
};

typedef struct {
    void *link;
    Node node;
    float scale;
    float duration;
    int variant;
    Obj *attachment;
    Vec3 attachment_basis[4];
    float relative_basis[12];
    unsigned char finished;
} State;

struct Obj {
    Matrix matrix;
    Model *model;
    unsigned char model_index;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char data[0x68];
} Region;

extern Table *D_00206D90;
extern Region D_0022F6F8[2];
extern int rand(void);
extern Obj *func_07C558(Entry *entry, unsigned int key, Matrix *m, int flags);
extern void func_123BA8(Vec3 *dst, Vec4 *source);
extern void func_126890(Matrix *dst, Matrix *source, int a2);
extern void func_128118(float *out, float *a, float *b);
extern int func_081D90(void *low, void *high, void *query);
extern void func_095570(Region *region, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ Entry *FindEntry(void)
{
    Table *table = D_00206D90;
    unsigned int i;
    for (i = 0; i < table->count; ++i) {
        Entry *entry = &table->entries[i];
        if (entry->key == 0x702127E9u)
            return entry;
    }
    return 0;
}

static __inline__ int IsUnit(const Vec4 *v)
{
    return __builtin_fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 0.00001f;
}

Obj *func_192048(void *link, Matrix *matrix, Obj *attachment, float duration)
{
    unsigned int use_primary = (rand() >> 30) != 0;
    Entry *entry = FindEntry();
    Obj *object = 0;
    State *state;
    ModelSlot *slot;
    unsigned int flags;
    Vec4 low, high;
    float factor;

    if (entry != 0)
        object = func_07C558(entry, use_primary ? 0x702127E9u : 0xC373C5F6u, matrix, 255);
    if (object == 0) {
        entry = FindEntry();
        if (entry != 0)
            object = func_07C558(entry, use_primary ? 0xC373C5F6u : 0x702127E9u, matrix, 255);
        if (object == 0)
            return 0;
    }
    state = object->state;
    state->link = link;
    if (attachment != 0 && (attachment->model->attachment->flags & 8u) != 0
        && IsUnit(&attachment->matrix.rows[0]) && IsUnit(&attachment->matrix.rows[1])
        && IsUnit(&attachment->matrix.rows[2])) {
        Matrix inverse;
        state->attachment = attachment;
        func_123BA8(state->attachment_basis, attachment->matrix.rows);
        func_126890(&inverse, &state->attachment->matrix, 0);
        func_128118(state->relative_basis, (float *)&object->matrix, (float *)&inverse);
    } else {
        state->attachment = 0;
    }
    state->duration = duration;
    state->finished = 0;
    state->scale = 0.1f;
    state->variant = (rand() >> 30) != 0 ? 1 : 2;
    object->timer = 105.0f;
    state->node.kind = 2;
    state->node.object = object;
    state->node.previous_link = 0;
    state->node.next = 0;

    slot = &object->model->slots[object->model_index];
    flags = (object->flags & 0x1420u) | 1u;
    if (slot->part0C != 0)
        flags |= 0x80u;
    if (slot->part10 != 0)
        flags |= 0x100u;
    if (slot->part14 != 0)
        flags |= 0x200u;
    if (object->model->mode == 1)
        flags |= 0x800u;
    if (object->flags & 8u)
        flags |= 0x400u;
    if (func_081D90(&low, &high, state->node.object) != 0) {
        int far = 8.0f < high.x - low.x || 8.0f < high.z - low.z;
        state->node.far = far;
        func_095570(&D_0022F6F8[far], &state->node, &low, &high, flags | 0x10u);
    }

    factor = state->scale;
    object->matrix.rows[1].x *= factor;
    object->matrix.rows[1].y *= factor;
    object->matrix.rows[1].z *= factor;
    factor = state->scale;
    object->matrix.rows[0].x *= factor;
    object->matrix.rows[0].y *= factor;
    object->matrix.rows[0].z *= factor;
    factor = state->scale;
    object->matrix.rows[2].x *= factor;
    object->matrix.rows[2].y *= factor;
    object->matrix.rows[2].z *= factor;
    return object;
}
