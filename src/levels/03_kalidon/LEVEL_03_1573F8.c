/* RAC5 role
 * Symbol: func_1573F8
 * Name: UpdatePathPieces
 * Kind: descriptive
 * Subsystem: Level objects / Path movement
 * Confidence: medium
 * Behavior: Per-frame update of a group of up to twelve pieces that follow
 *   path nodes. A piece in state 2 moves toward its current node by the
 *   group's speed; when it is close enough it goes to the next node, and at
 *   the last one it runs its arrival callback or changes to state 4. While it
 *   is still far away its forward axis is turned slowly toward the node and
 *   its other two axes are rebuilt, then the class callback runs. A piece in
 *   state 4 sinks by a fixed amount per frame until it touches the ground
 *   volume, where it is marked as done.
 * Evidence: The node index per piece counts up to the count stored in the
 *   path record, and func_084588 tests the piece position against the volume
 *   of the group. What the pieces are is not visible in this body.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1573F8; one complete USA placement
 */

/* LEVEL_03.REL:0x1573F8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;
typedef struct TriggerVolume TriggerVolume;

typedef struct ClassInfo {
    char pad_00[0x28];
    void (*moved)(Obj *o);
} ClassInfo;

typedef struct Class {
    char pad_00[0x10];
    ClassInfo *info;
} Class;

typedef struct Path {
    char pad_00[4];
    Vec4 *nodes;
    char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct Group {
    Path *path;
    char pad_04[0xC];
    TriggerVolume *ground;
    float speed;
    char pad_18[8];
    Obj *pieces[12];
    void (*arrived[14])(Obj *piece);
    unsigned char state[12];
    unsigned char node[16];
    unsigned char count;
} Group;

struct Obj {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    Class *type;
    char pad_44[1];
    unsigned char mode;
    char pad_46[0xE];
    Group *group;
    char pad_58[0xC];
    unsigned int flags;
};

extern float sqrtf(float x);
extern int func_084588(const TriggerVolume *volume, const float *point);

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Lerp(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ float LerpFloat(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ int SetLength(Vec3 *out, const Vec3 *v, float length)
{
    float squared = LengthSquared(v);
    float scale;

    if (squared < 2.3841858e-07f)
        return 0;
    squared = sqrtf(squared);
    scale = length / squared;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = LengthSquared(v);
    float inverse;

    if (squared < 2.3841858e-07f)
        return;
    squared = sqrtf(squared);
    inverse = 1.0f / squared;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void SetArrived(Obj *self, unsigned char index)
{
    Group *group = self->group;

    group->state[index] = 1;
    group->pieces[index]->flags |= 0x20;
    group->pieces[index]->flags |= 0x10;
}

void func_1573F8(Obj *self, float time)
{
    Group *group = self->group;
    unsigned int i;
    Obj *piece;
    const Vec3 *node;
    Vec4 delta;
    Vec4 step;
    Vec4 direction;
    Vec3 *forward;

    for (i = 0; i < group->count; i++) {
        piece = group->pieces[i];
        switch (group->state[i]) {
        case 1:
            break;
        case 2:
            if (group->path == 0)
                break;
            node = (const Vec3 *)&group->path->nodes[group->node[i]];
            if (self->mode != 2)
                break;
            Sub((Vec3 *)&delta, node, (Vec3 *)&piece->pos);
            if (SetLength((Vec3 *)&step, (Vec3 *)&delta, group->speed * time) & 0xFF)
                Add((Vec3 *)&piece->pos, (Vec3 *)&piece->pos, (Vec3 *)&step);
            if (LengthSquared((Vec3 *)&delta) <= 0.5f) {
                if (group->node[i] == group->path->count - 1) {
                    if (group->arrived[i] != 0) {
                        group->arrived[i](group->pieces[i]);
                        self->mode = 0;
                    } else {
                        group->state[i] = 4;
                    }
                    break;
                }
                group->node[i]++;
            } else {
                direction.w = 0.0f;
                Sub((Vec3 *)&direction, node, (Vec3 *)&piece->pos);
                Normalize((Vec3 *)&direction);
                forward = (Vec3 *)&piece->forward;
                forward->x = LerpFloat(piece->forward.x, direction.x, 0.028f);
                forward->y = LerpFloat(piece->forward.y, direction.y, 0.028f);
                forward->z = LerpFloat(piece->forward.z, direction.z, 0.028f);
                Normalize((Vec3 *)&piece->forward);
                Cross((Vec3 *)&piece->right, (Vec3 *)&piece->up, (Vec3 *)&piece->forward);
                Cross((Vec3 *)&piece->up, (Vec3 *)&piece->forward, (Vec3 *)&piece->right);
            }
            if (piece->type->info->moved != 0)
                piece->type->info->moved(piece);
            break;
        case 4:
            piece->pos.y += -0.32666668f;
            if (func_084588(group->ground, &piece->pos.x))
                SetArrived(self, i);
            break;
        }
    }
}
