/* RAC5 role
 * Symbol: func_15CA30
 * Name: HoldObjectOnHand
 * Kind: descriptive
 * Subsystem: Actors / Attachment
 * Confidence: medium
 * Behavior: Works only in state 20 and carries a linked object with joint 24
 *   of a creature. On the first frame it stores the rotation of the object
 *   relative to the joint, chooses the nearer of two fixed grip rotations and
 *   stores the offset. Afterwards it blends both toward the grip while the
 *   frame count runs down and writes the matrix of the object. Without a grip
 *   it clears the link and leaves the state.
 * Evidence: func_07CEB0 reads the joint, func_124258 inverts a matrix,
 *   func_123068 and func_123018 convert between matrix and quaternion,
 *   func_1231B8 is the quaternion dot product, func_122D10 blends two
 *   rotations and func_15C260 changes the state. D_003939B8 holds the two
 *   grips set by LEVEL_01:0x15D210. Which creature and object use it is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15CA30; one complete USA placement
 */

/* LEVEL_01.REL:0x15CA30 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    Matrix *items[0x50];
    unsigned char flags[0x50];
} Links;

typedef struct {
    char pad_00[0x54];
    Links *links;
} Owner;

typedef struct {
    char pad_00[0x34];
    Owner *owner;
} Setup;

typedef struct {
    Quat rotation;
    Vec4 offset;
    char pad_20[0x40];
    int frames;
    char pad_64[4];
    Quat *grip;
    char pad_6C[0x10];
    signed char link;
} State;

typedef struct {
    Matrix matrix;
    char pad_40[5];
    unsigned char state;
    char pad_46[0xE];
    Setup *setup;
    State *data;
} Creature;

extern Quat D_003939B8[2];
extern Vec4 D_0021EA08;

extern float fabsf(float x);
extern float sqrtf(float x);
extern float func_07CEB0(Creature *creature, Matrix *out, int joint);
extern void func_125128(Matrix *out, Matrix *a, Matrix *b);
extern int func_124258(Matrix *out, const Matrix *matrix);
extern void func_123068(Quat *out, Matrix *matrix);
extern float func_1231B8(Quat *a, Quat *b);
extern void func_126100(Vec4 *out, Matrix *matrix, Vec4 *v);
extern void func_122D10(Quat *out, const Quat *from, const Quat *to, float t);
extern Matrix *func_123018(Matrix *out, Quat *rotation);
extern void func_15C260(Creature *creature, unsigned char from, unsigned char to);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void Set(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

void func_15CA30(Creature *creature)
{
    Setup *setup;
    State *state;
    Matrix *held;
    Matrix hand;
    Quat rotation;
    Vec4 offset;
    Matrix local;
    Matrix relative;

    if (creature->state != 20)
        return;
    setup = creature->setup;
    state = creature->data;
    held = setup->owner->links->items[state->link];
    func_07CEB0(creature, &hand, 24);
    func_125128(&hand, &hand, &creature->matrix);
    if (state->frames == 4) {
        float first;
        float second;

        func_124258(&local, &hand);
        func_125128(&relative, held, &local);
        Normalize(&relative.right);
        Normalize(&relative.up);
        Normalize(&relative.forward);
        func_123068(&state->rotation, &relative);
        first = fabsf(func_1231B8(&state->rotation, &D_003939B8[0]));
        second = fabsf(func_1231B8(&state->rotation, &D_003939B8[1]));
        if (second < first)
            state->grip = &D_003939B8[0];
        else
            state->grip = &D_003939B8[1];
        func_126100(&state->offset, &hand, &D_0021EA08);
        Subtract(&state->offset, &held->position, &state->offset);
    } else if (state->grip) {
        if (state->frames > 0) {
            float t = (float)state->frames * 0.25f;

            Scale(&offset, &state->offset, t);
            func_122D10(&rotation, state->grip, &state->rotation, t);
        } else {
            Set(&offset, 0.0f, 0.0f, 0.0f, 0.0f);
            rotation = *state->grip;
        }
        func_123018(&local, &rotation);
        Set(&local.position, D_0021EA08.x, D_0021EA08.y, D_0021EA08.z, D_0021EA08.w);
        func_125128(held, &local, &hand);
        Normalize(&held->right);
        Normalize(&held->up);
        Normalize(&held->forward);
        Add(&held->position, &held->position, &offset);
    } else {
        setup->owner->links->flags[state->link] &= ~1;
        state->link = -1;
        func_15C260(creature, creature->state, 4);
    }
}
