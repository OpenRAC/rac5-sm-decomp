/* RAC5 role
 * Symbol: func_199230
 * Name: UpdateQuarkChainsaw
 * Kind: descriptive
 * Subsystem: Moby classes / QuarkChainsaw
 * Confidence: high
 * Behavior: Per-frame update of the chainsaw thrown by Quark. In state 0 it
 *   ages, is removed after seven seconds, moves by its velocity, spins around
 *   its own up axis and has its three axes normalized again. It then sweeps a
 *   probe of length 1.75 backward from a point in front of it: a hit object
 *   with a damage handler receives damage from the tuning table and the
 *   chainsaw is removed, any other hit is passed to func_199188. In state 1 it
 *   fades out over one second and is removed.
 * Evidence: The class table names this slot QuarkChainsaw::update.
 *   func_01FED8 is the segment probe that fills a contact record with an
 *   object and a type, and D_00208D00 is the tuning table indexed by the level
 *   number, the slot returned by func_0270A8 and a column. func_19AAC0 and
 *   func_19AB10 receive the linked trail object; their purpose is only
 *   inferred.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x19A6C8
 */

/* LEVEL_05.REL:0x19A6C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad00[0x20];
    int (*hit)(Object *object, int kind, int type, Vec4 *position, Vec4 *direction, Object *source, float damage);
} Model;

typedef struct {
    Vec3 velocity;
    Object *trail;
} ChainsawState;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    char pad44;
    unsigned char mode;
    char pad46[0x58 - 0x46];
    ChainsawState *state;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    unsigned int color;
    char pad6C[4];
    float age;
};

typedef struct {
    char pad00[0x10];
    Object *object;
    int type;
    char pad18[8];
} Contact;

typedef struct {
    char pad00[0x20];
    float values[4][4][4];
} TuningTable;

extern Vec4 D_00212C10;
extern int D_002096F0;
extern TuningTable D_00208D00;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float func_025B68(void);
extern void func_11FD58(float *matrix, Vec4 *axis, float angle);
extern void func_121498(Object *out, Object *object, float *matrix);
extern int func_01FED8(float length, float *distance, Contact *contact, Vec4 *from, Vec4 *direction, int a, int b, int c);
extern int func_0270A8(void);
extern void func_079CF8(Object *object, int notify);
extern void func_199188(Object *object);
extern int func_199900(Object *object);
extern void func_19AAC0(Object *trail);
extern void func_19AB10(Object *trail);

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec4 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

static __inline__ void Negate(Vec4 *out, const Vec4 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int IsClose(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

static __inline__ void Normalize(Vec4 *vector)
{
    float square;
    float inverse;
    unsigned char is_unit;

    square = Dot(vector, vector);
    is_unit = IsClose(square, 1.0f);
    if (!is_unit) {
        if (!(square < 2.3841858e-07f)) {
            inverse = 1.0f / Sqrt(square);
            Scale(vector, inverse);
        }
    }
}

static __inline__ float GetTuning(int column)
{
    return D_00208D00.values[D_002096F0 - 1][func_0270A8()][column];
}

void func_199230(Object *object)
{
    ChainsawState *state;
    float spin[12];
    Contact contact;
    Vec4 from;
    Vec4 direction;
    float distance;
    float elapsed;

    state = object->state;
    if (state->trail != 0 && (state->trail->flags & 9) != 1)
        state->trail = 0;

    if (object->mode == 0) {
        object->age += 1.0f / 25.0f;
        if (object->age >= 7.0f) {
            func_079CF8(object, 1);
            return;
        }
        elapsed = func_025B68() * (0.33333334f * STEP);
        AddScaled(&object->position, &object->position, (Vec4 *)&state->velocity, elapsed);
        func_11FD58(spin, &object->up, -STEP);
        func_121498(object, object, spin);
        Normalize(&object->up);
        Normalize(&object->forward);
        Normalize(&object->right);
        AddScaled(&from, &object->position, &object->right, 0.5f);
        direction = D_00212C10;
        Negate(&direction, &object->right);
        if (state->trail != 0)
            func_19AAC0(state->trail);
        if (func_01FED8(1.75f, &distance, &contact, &from, &direction, 0x28, 0, 0)) {
            if (contact.type == 2) {
                Object *target = contact.object;

                if (target->model->hit != 0) {
                    if (state->trail != 0)
                        func_19AB10(state->trail);
                    target->model->hit(target, 1, 2, &object->position, &direction, object, GetTuning(2));
                    func_079CF8(object, 1);
                    return;
                }
                func_199188(object);
            } else {
                func_199188(object);
            }
        }
        func_199900(object);
        if (state->trail != 0)
            func_19AB10(state->trail);
    } else if (object->mode == 1) {
        object->age += 1.0f / 25.0f;
        if (object->age > 1.0f)
            object->age = 1.0f;
        object->color = (object->color & 0xFFFFFF) | (((int)(object->age * -255.0f) + 255) << 24);
        if (object->age >= 1.0f)
            func_079CF8(object, 1);
    }
}
