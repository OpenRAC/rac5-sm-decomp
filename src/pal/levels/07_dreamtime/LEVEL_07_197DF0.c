/* RAC5 role
 * Symbol: func_197DF0
 * Name: UpdateDreamClover
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl07Clover
 * Confidence: high
 * Behavior: Update callback of the clover. It switches between its rest and
 *   carry states when the player steps on or off, then swings its head and,
 *   ten times slower, its stem around a stored axis with a speed that grows to
 *   0.03. When the swing angle passes zero it reverses the axis and restarts
 *   the swing. The head is placed 16.5 units along the second axis of the
 *   stem; when the player stands on it, the movement of the head is stored for
 *   the player. Finally the object takes the head's matrix and its grid node
 *   is refreshed.
 * Evidence: The function is the update slot of the Lvl07Clover class.
 *   func_1983A8 tests whether the player's current target is this object,
 *   func_127410 builds a rotation from an axis and an angle, func_1289F8
 *   applies it, and func_083F28 and func_0973F8 refresh the node in one of the
 *   two grids at D_00244FF8. What func_1983F0 starts besides setting the speed
 *   to -0.03 is not known.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x199250
 */

/* LEVEL_07.REL:0x199250 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 side;
    float w0C;
    Vec3 up;
    float w1C;
    Vec3 forward;
    float w2C;
    Vec3 position;
    float w3C;
} Matrix;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xB];
    unsigned char region_0F;
    Object *object_10;
    struct Node *back_14;
} Node;

typedef struct {
    Node node;
    float speed;
    float angle;
    Vec3 axis;
} State;

typedef struct {
    Matrix *head;
    Matrix *stem;
} Params;

struct Object {
    Matrix matrix;
    char pad_40[5];
    unsigned char state_45;
    char pad_46[0xE];
    Params *params;
    State *state;
};

typedef struct {
    char pad_00[0x68];
} Region;

typedef struct {
    char pad_00[0xAA4];
    Vec3 carry;
} Player;

extern Player D_0024AA40;
extern Region D_00244FF8[];

extern long func_1983A8(Object *o);
extern void func_1983F0(Object *o);
extern void func_127410(float *rotation, Vec3 *axis, float angle);
extern void func_1289F8(Matrix *out, Matrix *in, float *rotation);
extern int func_083F28(Vec4 *lo, Vec4 *hi, Object *o);
extern void func_0973F8(Region *region, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(Vec3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->w2C = in->w2C;
    out->side.x = in->side.x;
    out->side.y = in->side.y;
    out->side.z = in->side.z;
    out->w0C = in->w0C;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->w1C = in->w1C;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->w3C = in->w3C;
}

static __inline__ int IsLarge(float dx, float dz)
{
    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Unlink(Node *n)
{
    if (n->back_14 != 0) {
        n->back_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->back_14 = n->back_14;
        }
        n->back_14 = 0;
    }
}

static __inline__ void Attach(Node *node, int index, Vec4 *lo, Vec4 *hi, unsigned int flags)
{
    int region = index;

    Unlink(node);
    node->region_0F = index;
    func_0973F8(&D_00244FF8[region], node, lo, hi, flags);
}

static __inline__ void UpdateBounds(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_083F28(&lo, &hi, node->object_10)) {
        float dx = hi.x - lo.x;
        float dz = hi.z - lo.z;
        int region = IsLarge(dx, dz);

        Attach(node, region, &lo, &hi, flags);
    } else {
        Unlink(node);
    }
}

void func_197DF0(Object *o)
{
    Params *params = o->params;
    State *state = o->state;
    Matrix *head = params->head;
    Matrix *stem;
    Player *player;
    Vec3 previous;
    float rotation[12];
    long carried;

    if (o->state_45 == 0) {
        if (func_1983A8(o)) {
            func_1983F0(o);
        }
    } else if (o->state_45 == 2) {
        if (!func_1983A8(o)) {
            func_1983F0(o);
        }
    }
    carried = func_1983A8(o);
    Copy(&previous, &head->position);
    state->speed += (0.003000000026077032f * STEP * STEP);
    if (state->speed > 0.036f) {
        state->speed = 0.036f;
    }
    state->angle += state->speed;
    if (state->angle > 0.0f) {
        if (carried) {
            o->state_45 = 2;
        } else {
            o->state_45 = 0;
        }
        state->speed = -(state->speed - state->angle);
        Negate(&state->axis);
        state->angle = 0.0f;
    }
    func_127410(rotation, &state->axis, state->speed);
    func_1289F8(head, head, rotation);
    stem = params->stem;
    func_127410(rotation, &state->axis, state->speed * 0.10000000149011612f);
    func_1289F8(stem, stem, rotation);
    AddScaled(&head->position, &stem->position, &stem->up, 16.5f);
    player = &D_0024AA40;
    if (carried) {
        Sub(&player->carry, &head->position, &previous);
    }
    CopyMatrix(&o->matrix, head);
    UpdateBounds(&state->node, 0x681);
}
