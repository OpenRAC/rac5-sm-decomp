/* Sample scene markers, scale the actor offsets and update the selected object. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float w;
} Vec4;

typedef struct {
    unsigned char pad00[0x10];
    float scale;
} ModelScale;

typedef struct {
    unsigned char pad00[0x1C];
    ModelScale *properties;
} Model;

typedef struct {
    unsigned char pad00[4];
    Model *model;
    unsigned char pad08[0x2C];
} ModelEntry;

typedef struct {
    unsigned char pad00[4];
    ModelEntry *entries;
} ModelList;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
} MarkerObject;

typedef struct {
    Vec4 base;
    Vec4 special;
    Vec4 first;
    Vec4 second;
    Vec4 saved_base;
    unsigned char pad50[0x4D];
    unsigned char slot;
    unsigned char pad9E;
    unsigned char bank;
    unsigned char padA0[0x11];
    unsigned char update_marker;
    unsigned char transform_offsets;
    unsigned char padB3[0x2D];
    MarkerObject *first_bank[6];
    MarkerObject *second_bank[6];
} ActorState;

typedef struct {
    Vec4 matrix[4];
    ModelList *models;
    unsigned char model_index;
    unsigned char mode;
    unsigned char pad46[0x0E];
    ActorState *state;
} Actor;

extern const Vec3 D_00230D88;
extern char *func_08BB88(unsigned int index, int enabled);
extern void func_1A1860(Actor *actor);
extern void func_124060(Vec3 *out, Actor *actor, Vec3 *offset);

static __inline__ void copy_position(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void scale_position(Vec3 *position, float scale)
{
    position->x *= scale;
    position->y *= scale;
    position->z *= scale;
}

void func_1A0B40(Actor *actor)
{
    ActorState *state = actor->state;
    float scale = actor->models->entries[actor->model_index].model->properties->scale;
    Vec3 position;
    MarkerObject *target;
    unsigned int marker;

    copy_position(&state->base.position, (const Vec3 *)func_08BB88(0x1F, 1));
    if (actor->mode == 9)
        copy_position(&state->saved_base.position, &state->base.position);

    if (actor->mode == 0x16)
        marker = 0x3A;
    else if (actor->mode == 0x18)
        marker = 0x39;
    else
        marker = 0x3B;
    copy_position(&state->first.position, (const Vec3 *)func_08BB88(marker, 1));
    copy_position(&state->second.position, (const Vec3 *)func_08BB88(0x3C, 1));

    if (actor->mode != 0x23) {
        copy_position(&state->special.position, (const Vec3 *)func_08BB88(0x2F, 1));
        scale_position(&state->special.position, scale);
    }
    scale_position(&state->base.position, scale);
    scale_position(&state->first.position, scale);
    scale_position(&state->second.position, scale);

    if (state->transform_offsets)
        func_1A1860(actor);
    if (state->update_marker) {
        func_124060(&position, actor, &state->first.position);
        if (state->bank == 0)
            target = state->first_bank[state->slot];
        else
            target = state->second_bank[state->slot];
        copy_position(&target->position, &position);
        target->position.x += D_00230D88.x * -1.5f;
        target->position.y += D_00230D88.y * -1.5f;
        target->position.z += D_00230D88.z * -1.5f;
    }
}
