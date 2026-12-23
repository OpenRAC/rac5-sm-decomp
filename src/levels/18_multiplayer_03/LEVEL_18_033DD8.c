/* RAC5 role
 * Symbol: func_033DD8
 * Name: UpdatePlayerAttachments
 * Kind: descriptive
 * Subsystem: Player / Attached parts
 * Confidence: medium
 * Behavior: Runs once per frame for the model of a player. It plays two
 *   pending animation events, then places the two attached items on the bones
 *   that fit the current weapon class: each bone matrix is scaled with the
 *   model, combined with the transform of the player, optionally stretched to
 *   one axis length, and the second item is turned around. It then updates six
 *   more parts, raises the items by the height offset of the player, moves the
 *   two arm helpers and marks the player as updated.
 * Evidence: func_07CBF0 returns a bone matrix, func_102640 combines
 *   matrices, func_020B30 returns the number that selects one of three bones,
 *   func_05C148 decides whether the item is written directly or into a matrix
 *   kept in the player, and func_033AD0 places the six parts. The names of the
 *   two events and of the weapon classes are not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x033DD8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x033DD8 */
typedef struct Owner Owner;
typedef struct Actor Actor;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    char pad00[0x10];
    float translation_scale;
} RenderModel;

typedef struct {
    char pad00[0x1C];
    const RenderModel *render_model;
} Model;

typedef struct {
    char pad00[4];
    const Model *model;
    char pad08[0x2C];
} ModelVariant;

typedef struct {
    char pad00[4];
    const ModelVariant *variants;
} ActorClass;

typedef struct {
    char pad00[0xE4];
    Owner *owner;
} ActorRuntime;

struct Actor {
    Matrix matrix;
    const ActorClass *class_info;
    unsigned char variant;
    char pad45[3];
    ActorRuntime *runtime;
    char pad4C[0x18];
    unsigned int flags;
};

struct Owner {
    Matrix matrix;
    char pad40[0xC0];
    short kind;
    char pad102[0x46E];
    unsigned char pending_66;
    unsigned char pending_5F;
    char pad572[0x2A];
    Actor *reference;
    char pad5A0[4];
    Matrix *primary_attachment;
    Matrix *secondary_attachment;
    char pad5AC[0x28];
    Actor *position_source;
    char pad5D8[0x14];
    char auxiliary_primary[0x1BC];
    char auxiliary_secondary[0x1B8];
    unsigned long flags;
    char pad968[0x2C];
    float vertical_offset;
    char pad998[0x30];
    float basis_length;
    unsigned char rescale_basis;
    char pad9CD[0x37];
    Matrix primary_transform;
    Matrix secondary_transform;
    char padA84[0x548];
    unsigned char updated;
};

extern unsigned int D_001A36BC;
extern unsigned int D_001A36C0;
extern unsigned int D_001A36C4;
extern unsigned int D_001A36C8;
extern const Matrix *func_07CBF0(unsigned int index, int enabled);
extern void func_056E38(Owner *owner);
extern void func_03BAA0(Owner *owner, int index);
extern void func_06F6C8(Actor *actor, float *position, int index);
extern int func_020B30(Owner *owner);
extern int func_05C148(Owner *owner);
extern void func_102640(Matrix *out, const Matrix *bone, const Actor *reference);
extern void func_0336B8(Owner *owner);
extern void func_033AD0(Owner *owner, Actor *actor, int mode);
extern void func_033CB0(Owner *owner);
extern void func_025E18(void *auxiliary, Owner *owner, float scale, float dy);
extern float sqrtf(float);

static __inline__ void rescale(Vec4 *v, float length)
{
    float length_squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float factor;

    if (!(length_squared < 2.384185791015625e-07f)) {
        factor = length / sqrtf(length_squared);
        v->x *= factor;
        v->y *= factor;
        v->z *= factor;
    }
}

static __inline__ void scale(Vec4 *v, float factor)
{
    v->x *= factor;
    v->y *= factor;
    v->z *= factor;
}

static __inline__ void negate(Vec4 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

void func_033DD8(Actor *actor)
{
    Owner *owner = actor->runtime->owner;
    const unsigned long skip_attachment = (1UL << 60) | (1UL << 43);
    const Matrix *bone;
    Matrix matrix;
    Matrix *out;
    const RenderModel *model;
    unsigned int mode;
    float length;

    if (actor->flags & 0x20)
        return;

    if (owner->kind == 0x22)
        func_056E38(owner);
    if (owner->pending_66 != 0) {
        func_03BAA0(owner, 0x66);
        owner->pending_66 = 0;
    } else if (owner->pending_5F != 0) {
        func_03BAA0(owner, 0x5F);
        owner->pending_5F = 0;
    }
    if (owner->position_source != 0)
        func_06F6C8(actor, &owner->position_source->matrix.row[3].x, 3);

    mode = func_020B30(owner);
    if (mode - 1 < 3 || mode == 8 || mode == 5 || mode == 6)
        bone = func_07CBF0(D_001A36BC, 1);
    else if (mode == 7 || mode == 4)
        bone = func_07CBF0(D_001A36C8, 1);
    else
        bone = func_07CBF0(D_001A36C4, 1);

    if (owner->primary_attachment != 0 && !(owner->flags & skip_attachment)) {
        out = &owner->primary_transform;
        if (!func_05C148(owner))
            out = owner->primary_attachment;
        matrix = *bone;
        scale(&matrix.row[3],
            owner->reference->class_info->variants[actor->variant].model->render_model->translation_scale);
        owner->matrix.row[3].w = 1.0f;
        owner->reference->matrix.row[3].w = 1.0f;
        func_102640(out, &matrix, owner->reference);
        if (owner->rescale_basis != 0) {
            length = owner->basis_length;
            rescale(&out->row[2], length);
            rescale(&out->row[1], length);
            rescale(&out->row[0], length);
        }
        if (out != &owner->primary_transform)
            owner->primary_transform = *out;
    }

    if (bone != 0 && owner->secondary_attachment != 0 && !(owner->flags & skip_attachment)) {
        out = &owner->secondary_transform;
        matrix = *func_07CBF0(D_001A36C0, 1);
        if (!func_05C148(owner))
            out = owner->secondary_attachment;
        scale(&matrix.row[3],
            owner->reference->class_info->variants[actor->variant].model->render_model->translation_scale);
        owner->matrix.row[3].w = 1.0f;
        owner->reference->matrix.row[3].w = 1.0f;
        func_102640(out, &matrix, owner->reference);
        if (owner->rescale_basis != 0) {
            length = owner->basis_length;
            rescale(&out->row[2], length);
            rescale(&out->row[1], length);
            rescale(&out->row[0], length);
        }
        negate(&out->row[2]);
        negate(&out->row[1]);
        if (out != &owner->secondary_transform)
            owner->secondary_transform = *out;
    }

    func_0336B8(owner);
    func_033AD0(owner, actor, 0);
    func_033CB0(owner);
    if (owner->primary_attachment != 0)
        owner->primary_attachment->row[3].y += owner->vertical_offset;
    if (owner->secondary_attachment != 0)
        owner->secondary_attachment->row[3].y += owner->vertical_offset;

    model = owner->reference->class_info->variants[actor->variant].model->render_model;
    func_025E18(owner->auxiliary_primary, owner, model->translation_scale, owner->vertical_offset);
    func_025E18(owner->auxiliary_secondary, owner, model->translation_scale, owner->vertical_offset);
    owner->updated = 1;
}
