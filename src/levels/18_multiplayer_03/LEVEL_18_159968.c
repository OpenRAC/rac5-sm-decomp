/* RAC5 role
 * Symbol: func_159968
 * Name: InitAttachSlot
 * Kind: inferred
 * Subsystem: Objects / Attachment slots
 * Confidence: low
 * Behavior: Fills one slot of an object when it is still empty. It stores
 *   the source transform and its up axis, copies the four rows, transforms the
 *   reference axis of the slot by the frame of the object and keeps the
 *   horizontal unit direction of that axis or of its opposite, whichever has
 *   the smaller angle to the up axis.
 * Evidence: func_103040 multiplies a matrix by a vector and func_101B48
 *   returns the angle between two vectors through acosf. A non-zero source
 *   pointer marks a used slot. What is attached through the slots is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x159968; one complete USA placement
 */

/* LEVEL_18.REL:0x159968 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Transform;

typedef struct {
    Transform transform;
    int f_40;
    const Transform *source;
    Vec3 axis;
    Vec3 direction;
    int f_60;
    char pad_64[0x74 - 0x64];
} Slot;

typedef struct {
    int f_00;
    Slot slots[1];
} Table;

typedef struct {
    char pad_00[0xC];
    const Transform *frame_0C;
} Setup;

typedef struct {
    char pad_00[0x54];
    Setup *setup;
    Table *table;
} Obj;

extern const Vec4 D_001D6328[];

extern float sqrtf(float x);
extern void func_103040(Vec4 *dst, const Transform *mat, const Vec4 *vec);
extern float func_101B48(const Vec3 *a, const Vec3 *b, int mode);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void CopyTransform(Transform *d, const Transform *s)
{
    d->forward.v.x = s->forward.v.x;
    d->forward.v.y = s->forward.v.y;
    d->forward.v.z = s->forward.v.z;
    d->forward.w = s->forward.w;
    d->right.v.x = s->right.v.x;
    d->right.v.y = s->right.v.y;
    d->right.v.z = s->right.v.z;
    d->right.w = s->right.w;
    d->up.v.x = s->up.v.x;
    d->up.v.y = s->up.v.y;
    d->up.v.z = s->up.v.z;
    d->up.w = s->up.w;
    d->position.v.x = s->position.v.x;
    d->position.v.y = s->position.v.y;
    d->position.v.z = s->position.v.z;
    d->position.w = s->position.w;
}

static __inline__ void Normalize(Vec3 *n, const Vec3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    n->x = inv * v->x;
    n->y = inv * v->y;
    n->z = inv * v->z;
}

void func_159968(Obj *o, const Transform *source, unsigned char index)
{
    Slot *slot;
    Setup *setup;
    Vec4 axis;
    Vec4 opposite;

    slot = &o->table->slots[index];
    setup = o->setup;
    if (slot->source == 0) {
        slot->source = source;
        slot->f_40 = 0;
        slot->f_60 = 0;
        Copy3(&slot->axis, &source->up.v);
        func_103040(&axis, setup->frame_0C, &D_001D6328[index]);
        opposite.v.x = -axis.v.x;
        opposite.v.y = -axis.v.y;
        opposite.v.z = -axis.v.z;
        opposite.w = 0.0f;
        if (func_101B48(&source->up.v, &axis.v, 0) < func_101B48(&source->up.v, &opposite.v, 0)) {
            axis.v.y = 0.0f;
            Normalize(&slot->direction, &axis.v);
        } else {
            opposite.v.y = 0.0f;
            Normalize(&slot->direction, &opposite.v);
        }
        CopyTransform(&slot->transform, source);
    }
}
