/* RAC5 role
 * Symbol: func_169D40
 * Name: RunDropshipArrival
 * Kind: descriptive
 * Subsystem: Dreamtime / Dropship
 * Confidence: medium
 * Behavior: Runs one frame of the arrival sequence of the dropship, step by
 *   step. It first waits until the object below is found, then starts a camera
 *   of its own and flies to its target with an eased speed and heading. Near
 *   the target the camera moves over to a point ahead of it, and then the
 *   three objects named by the settings are broken one after the other, 0.75
 *   seconds apart. At the end it marks the sequence as seen, gives the camera
 *   back and starts the next order. Once it has been seen it can be skipped
 *   with a button: the three objects are broken at once and the ship is put at
 *   its target.
 * Evidence: The caller is the per-frame update of the dropship, for its mode
 *   8. func_16AEE8 breaks an object, func_1671C0 creates the beam, func_001088
 *   installs a camera callback with the matrix D_003AAFE8, and D_0021BA10 is
 *   the flag that allows the skip. The names of the steps are inferred from
 *   the calls and are not confirmed.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x16B070
 */

/* LEVEL_07.REL:0x16B070 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Class;

typedef struct Node {
    struct Node *next;
    char pad04[8];
    unsigned short short_flags;
    char pad0E;
    unsigned char tree;
    Object *owner;
    struct Node *previous;
} Node;

typedef struct {
    char pad00[8];
    Object *target;
} Config;

typedef struct {
    char pad00[0x10];
    Object *targets[3];
} Settings;

typedef struct {
    Node node;
    char pad018[0x88];
    Vec3 point;
    Vec3 start_forward;
    float distance;
    float speed;
    float speed_velocity;
    Config *config;
    char pad0C8[0x10];
    Object *held;
    char pad0DC[0x36];
    unsigned char field_112;
} State;

struct Object {
    Matrix matrix;
    Class *type;
    unsigned char part;
    unsigned char mode;
    unsigned char step;
    char pad47[0xD];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char data[0x68];
} Tree;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    void *model;
    float height;
} Breakable;

typedef struct {
    Breakable first;
    Breakable tall;
} Breakables;

extern "C" {
extern float D_0020359C;
extern Breakables D_0021B9E8;
extern unsigned char D_0021BA10;
extern const Vec4 D_0022CB78;
extern const Vec4 D_0022CB88;
extern const Vec4 D_00234B50;
extern SpringSettings D_00234BD0;
extern Tree D_00244FF8[];
extern Matrix D_003AAFE8;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_001088(int index, void *update, Matrix *matrix);
extern void *func_001370(float *horizontal, float *vertical, int slot, Matrix *matrix);
extern void *func_003008(float *horizontal, float *vertical, int slot, int player);
extern Matrix *func_003450(void);
extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_089EB8(unsigned int value);
extern int func_08A058(int button);
extern void func_0973F8(Tree *tree, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_166550(Object *object);
extern void func_166AA0(Object *object);
extern void func_166E38(Object *object);
extern void func_1671C0(Object *object, void *value);
extern int func_168310(Object *object, Object **found);
extern void func_16AEE8(Object *object, State *state, Object *held);

void func_169D40(Object *object, State *state);
}

inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

inline int *MinInt(int *a, int *b)
{
    return *a < *b ? a : b;
}

inline void Spring(float *value, float target, float *velocity, float stiffness, float damping, float limit)
{
    int maximum = 2;
    int frames = (int)(D_0020359C * 59.998802185058594f);
    int count = *MinInt(&frames, &maximum);
    int i;

    for (i = 0; i < count; i++) {
        float next = (target - *value) * stiffness - *velocity * damping;

        *velocity = next;
        if (next > limit)
            *velocity = limit;
        else if (next < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

inline void SpringVector(Vec4 *value, const Vec4 *target, Vec3 *velocity, const SpringSettings *settings)
{
    Spring(&value->x, target->x, &velocity->x, settings->stiffness, settings->damping, settings->limit);
    Spring(&value->y, target->y, &velocity->y, settings->stiffness, settings->damping, settings->limit);
    Spring(&value->z, target->z, &velocity->z, settings->stiffness, settings->damping, settings->limit);
}

template <class A, class B> inline void Copy(A *out, const B *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Add(Vec4 *out, const Vec4 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

inline void AddScaled(Vec4 *out, const Vec4 *in, float s)
{
    out->x += in->x * s;
    out->y += in->y * s;
    out->z += in->z * s;
}

inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

inline void Scale(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

inline float Sqrt(float x)
{
    return sqrtf(x);
}

inline float Distance(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

inline void Normalize(Vec4 *v)
{
    float squared = Dot(v, v);

    if (squared < 2.3841858e-07f)
        return;
    Scale(v, 1.0f / sqrtf(squared));
}

template <class A, class B> inline float Smooth(const A *a, const B *b, float t)
{
    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

template <class A, class B> inline void SmoothVector(Vec4 *out, const A *a, const B *b, float t)
{
    out->x = Smooth(&a->x, &b->x, t);
    out->y = Smooth(&a->y, &b->y, t);
    out->z = Smooth(&a->z, &b->z, t);
}

inline float ArrivalSpeed(float t)
{
    if (t <= 0.0001f)
        return 0.16f;
    if (t >= 0.999f)
        return (0.33333334f * STEP);
    return 0.23999998f * (t * t * -2.0f * t + t * t * 3.0f) + 0.16f;
}

inline unsigned int NodeFlags(const Object *object)
{
    const Part *part = &object->type->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->field_0C == 0)
        flags = plain;
    if (part->field_10 != 0)
        flags |= 0x100;
    if (part->field_14 != 0)
        flags |= 0x200;
    if (object->type->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

inline int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

inline void Unlink(Node *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

inline void Insert(Node *node, Vec4 *low, Vec4 *high, int tree, unsigned int flags)
{
    Unlink(node);
    node->tree = tree;
    func_0973F8(&D_00244FF8[tree], node, low, high, flags);
}

inline void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, node->owner))
        Insert(node, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(node);
}

inline bool IsNear(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

inline void SetStep(Object *object, int step)
{
    object->step = step;
    object->timer = 0.0f;
}

inline void Finish(Object *object)
{
    func_001088(0, (void *)func_003008, 0);
    func_089EB8(2);
    func_166550(object);
}

void func_169D40(Object *object, State *state)
{
    Settings *settings = object->settings;
    Config *config = state->config;

    state->field_112 = 0;
    if (D_0021BA10 && func_08A058(4)) {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            func_16AEE8(object, state, settings->targets[i]);
            settings->targets[i] = 0;
        }
        CopyMatrix(&object->matrix, &config->target->matrix);
        Finish(object);
        return;
    }
    if (object->step == 0) {
        if (func_168310(object, &state->held)) {
            Copy(&state->point, &D_00234B50);
            func_1671C0(object, 0);
            SetStep(object, 1);
        }
    } else if (object->step == 1) {
        object->timer += (1.0f / 25.0f);
        if (object->timer >= 0.5f) {
            state->distance = Distance(&object->matrix.position, &config->target->matrix.position);
            Copy(&state->point, &D_0022CB78);
            Copy(&state->start_forward, &D_0022CB78);
            CopyMatrix(&D_003AAFE8, func_003450());
            func_089EB8(4);
            func_001088(0, (void *)func_001370, &D_003AAFE8);
            SetStep(object, 2);
        }
    } else if (object->step == 2) {
        Vec4 delta;
        Vec4 eye;
        float squared;

        Subtract(&delta, &config->target->matrix.position, &object->matrix.position);
        squared = Dot(&delta, &delta);
        if (squared >= 3.0f) {
            float distance = sqrtf(squared);
            float share = distance / state->distance;

            state->speed = ArrivalSpeed(share);
            SmoothVector(&object->matrix.forward, &config->target->matrix.forward, &state->start_forward, share);
            Normalize(&object->matrix.forward);
            Cross(&object->matrix.right, &D_0022CB88, &object->matrix.forward);
            Normalize(&object->matrix.right);
            Cross(&object->matrix.up, &object->matrix.forward, &object->matrix.right);
            Scale(&delta, state->speed / distance);
            Add(&object->matrix.position, &delta);
            Copy4(&eye, &func_003450()->position);
            UpdateNode(&state->node, NodeFlags(object) | 0x1010);
        } else {
            Vec4 aim;
            Object *target;

            func_166AA0(object);
            object->timer += (1.0f / 25.0f);
            if (object->timer > 1.0f)
                object->timer = 1.0f;
            target = config->target;
            Copy4(&aim, &target->matrix.position);
            AddScaled(&aim, &target->matrix.forward, 45.0f);
            SmoothVector(&eye, &func_003450()->position, &aim, object->timer);
            if (object->timer >= 1.0f) {
                SetStep(object, 3);
                return;
            }
        }
        {
            Vec4 direction;

            Subtract(&direction, &object->matrix.position, &D_003AAFE8.position);
            Normalize(&direction);
            SpringVector(&D_003AAFE8.forward, &direction, &state->point, &D_00234BD0);
            Cross(&D_003AAFE8.right, &D_0022CB88, &D_003AAFE8.forward);
            Normalize(&D_003AAFE8.right);
            Cross(&D_003AAFE8.up, &D_003AAFE8.forward, &D_003AAFE8.right);
            Copy(&D_003AAFE8.position, &eye);
        }
    } else if (object->step < 6) {
        int index;

        object->timer += (1.0f / 25.0f);
        index = object->step - 3;
        if (IsNear(object->timer, (1.0f / 25.0f))) {
            Copy(&state->point, &settings->targets[index]->matrix.position);
            state->point.y += D_0021B9E8.tall.height;
            func_1671C0(object, 0);
        } else if (object->timer > 0.75f) {
            func_16AEE8(object, state, settings->targets[index]);
            object->step++;
            object->timer = 0.0f;
            settings->targets[index] = 0;
        }
    } else {
        func_166E38(object);
        object->timer += (1.0f / 25.0f);
        if (object->timer >= 1.0f) {
            D_0021BA10 = 1;
            Finish(object);
        }
    }
}
