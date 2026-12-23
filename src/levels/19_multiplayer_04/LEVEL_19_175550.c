/* RAC5 role
 * Symbol: func_175550
 * Name: InitDirectedEmitter
 * Kind: descriptive
 * Subsystem: Effects / Object creation
 * Confidence: high
 * Behavior: Sets up a new emitter object. It builds an orthonormal frame
 *   around the given direction, turns it by a random angle about that
 *   direction and places it at the given position. It then picks a random
 *   launch angle between two limits and stores its sine and cosine times the
 *   speed, the strength twice, an age of 0, a random phase below 2048 and,
 *   when asked, the pointer to the owner position.
 * Evidence: LEVEL_01:0x1B2880 creates the object of class key 0x4AC0D376 and
 *   calls this function with the same values. The frame uses the fixed axis
 *   D_001CDF68 or D_001CDF48 depending on the third component of the
 *   direction. What the emitter shows is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x175550; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x175550 */
/* LEVEL_01.REL:0x1B29A8 -- starts an effect object along a direction: builds its axes with a random turn and picks a random launch angle. */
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
    float strength;
    int age;
    float rise;
    float travel;
    const Vec3 *owner;
    float start_strength;
    short phase;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[5];
    unsigned char mode;
    char pad46[0xE];
    State *state;
} Object;

extern Vec3 D_001CDF48;
extern Vec3 D_001CDF68;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline int RandomInt(int count)
{
    return rand() % count;
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float scale = 1.0f / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Move(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void RandomTurn(float *out)
{
    float angle = RandomUnit() * 2.0f * 3.1415927410125732f;

    out[0] = cosf(angle);
    out[1] = sinf(angle);
}

void func_175550(Object *object, const Vec3 *position, const Vec3 *direction, float strength, float speed, float low, float high, int follow)
{
    State *state;
    Vec4 forward;
    Vec4 right;
    float turn[2];
    float angle;
    float range;
    int count;

    object->mode = 0;
    object->position.w = 1.0f;
    object->right.w = 0.0f;
    object->up.w = 0.0f;
    object->forward.w = 0.0f;
    Copy(&object->up, direction);
    if (direction->z < 0.8f) {
        Cross(&object->right, &object->up, (Vec4 *)&D_001CDF68);
    } else {
        Cross(&object->right, &object->up, (Vec4 *)&D_001CDF48);
    }
    Normalize(&object->right);
    Cross(&object->forward, &object->right, &object->up);
    Copy(&object->position, position);
    range = high - low;
    count = 2048;
    RandomTurn(turn);
    Scale(&forward, &object->forward, turn[1]);
    AddScaled(&forward, &forward, &object->right, turn[0]);
    Scale(&right, &object->forward, -turn[0]);
    AddScaled(&right, &right, &object->right, turn[1]);
    Move(&object->right, &right);
    Move(&object->forward, &forward);
    state = object->state;
    angle = low + range * RandomUnit();
    state->rise = sinf(angle) * speed;
    state->travel = cosf(angle) * speed;
    state->strength = state->start_strength = strength;
    state->age = 0;
    state->phase = RandomInt(count);
    if (follow) {
        state->owner = position;
    } else {
        state->owner = 0;
    }
}
