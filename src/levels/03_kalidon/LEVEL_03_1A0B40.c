/* RAC5 role
 * Symbol: func_1A0B40
 * Name: UpdateMungoAttachPoints
 * Kind: descriptive
 * Subsystem: Boss / Mungo
 * Confidence: high
 * Behavior: Pose update of the boss Mungo. It copies the positions of the
 *   joints 0x1F, 0x3C and one of 0x39, 0x3A or 0x3B, chosen by the mode, into
 *   the state, and that of joint 0x2F except in mode 0x23, and scales them
 *   with the scale of the model. In mode 9 it also keeps the unscaled first
 *   point. When one flag is set it aligns the selected part with func_1A1860.
 *   When the other flag is set it moves the selected part of one of two rows
 *   to the point of the third joint, 1.5 units back along D_00230D88. Returns
 *   nothing.
 * Evidence: The activate callback Mungo::activate at LEVEL_03:0x19C2A0
 *   installs this function as the update of the pose and creates the two rows
 *   of six parts. func_08BB88 returns the position row of a joint matrix. What
 *   the parts are is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A0B40; one complete USA placement
 */

/* LEVEL_03.REL:0x1A0B40 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Point;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Part;

typedef struct {
    Point center;
    Point muzzle;
    Point start;
    Point end;
    Point origin;
    char pad_50[0x4D];
    unsigned char part;
    char pad_9E;
    unsigned char bank;
    char pad_A0[0x11];
    unsigned char carries;
    unsigned char aligned;
    char pad_B3[0x2D];
    Part *first[6];
    Part *second[6];
} State;

typedef struct {
    char pad_00[0x10];
    float scale;
} Shape;

typedef struct {
    char pad_00[0x1C];
    Shape *shape;
} Mesh;

typedef struct {
    int pad_00;
    Mesh *mesh;
    char pad_08[0x2C];
} Entry;

typedef struct {
    int pad_00;
    Entry *entries;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
    unsigned char entry;
    unsigned char mode;
    char pad_46[0x0E];
    State *state;
} Actor;

extern Vec3 D_00230D88;

extern Vec3 *func_08BB88(int joint, int current);
extern void func_1A1860(Actor *actor);
extern void func_124060(Vec3 *out, const void *matrix, const Vec3 *v);

static inline void Copy(Vec3 *to, const Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static inline void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void AddScaled(Vec3 *v, const Vec3 *step, float scale)
{
    v->x += step->x * scale;
    v->y += step->y * scale;
    v->z += step->z * scale;
}

static inline Part *GetPart(State *state)
{
    if (state->bank == 0) {
        return state->first[state->part];
    }
    return state->second[state->part];
}

void func_1A0B40(Actor *actor)
{
    State *state = actor->state;
    float scale = actor->model->entries[actor->entry].mesh->shape->scale;

    Copy(&state->center.v, func_08BB88(0x1F, 1));
    if (actor->mode == 9) {
        Copy(&state->origin.v, &state->center.v);
    }
    if (actor->mode == 0x16) {
        Copy(&state->start.v, func_08BB88(0x3A, 1));
    } else if (actor->mode == 0x18) {
        Copy(&state->start.v, func_08BB88(0x39, 1));
    } else {
        Copy(&state->start.v, func_08BB88(0x3B, 1));
    }
    Copy(&state->end.v, func_08BB88(0x3C, 1));
    if (actor->mode != 0x23) {
        Copy(&state->muzzle.v, func_08BB88(0x2F, 1));
        Scale(&state->muzzle.v, scale);
    }
    Scale(&state->center.v, scale);
    Scale(&state->start.v, scale);
    Scale(&state->end.v, scale);
    if (state->aligned) {
        func_1A1860(actor);
    }
    if (state->carries) {
        Vec3 position;
        Part *part;

        func_124060(&position, actor, &state->start.v);
        part = GetPart(state);
        Copy(&part->position, &position);
        AddScaled(&part->position, &D_00230D88, -1.5f);
    }
}
