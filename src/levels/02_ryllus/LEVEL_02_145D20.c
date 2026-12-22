/* RAC5 role
 * Symbol: func_145D20
 * Name: UpdateWarpSwarmEnd
 * Kind: inferred
 * Subsystem: Effects / Warp swarm
 * Confidence: medium
 * Behavior: Runs up to five steps of one eightieth of a second a frame for
 *   the last state of an effect. While its timer is positive, every orb turns
 *   around its object at a radius that shrinks with the timer, its size grows
 *   and is disturbed by four oscillators, and its trail point is updated. When
 *   the timer ends, each object is turned by an optional matrix, a spark is
 *   placed 0.3 units from it toward the player and 0.3 higher, and the object
 *   is released.
 * Evidence: The state switch at 0x13E7A8 calls this function for state 2 and
 *   the state 1 update writes the same records in D_003A8CF0 through
 *   func_0F4AC8. func_0F5AE0 receives index 2 and a position, and func_140610
 *   clears a flag of the object and stores the matrix. That func_0011D8
 *   returns the player is inferred from its use as an object with a position
 *   at offset 0x30.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x145D20; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x145D20 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix {
    float m[16];
} Matrix;

typedef struct Object {
    char pad_00[0x10];
    Vec3 up;
    char pad_1C[0x14];
    Vec3 position;
} Object;

typedef struct {
    float x;
    float y;
    float cosine;
    float sine;
} Oscillator;

typedef struct {
    Object *object;
    Vec3 side;
    char pad_10[0x18];
    float angle;
    float radius;
    Vec3 up;
    char pad_3C[0x2C];
    Oscillator waves[4];
} Orb;

typedef struct {
    char pad_00[0x28];
    unsigned int count;
    float phase;
    Matrix *turn;
    Orb orbs[1];
} Swarm;

typedef struct {
    char pad_00[0x58];
    Swarm *swarm;
    char pad_5C[0x14];
    float timer;
} Effect;

typedef struct {
    Vec3 position;
    Vec3 normal;
    float size;
    float phase;
} Sprite;

extern Object D_0022CD40;
extern Sprite D_003A8CF0[];

extern float cosf(float angle);
extern float sqrtf(float x);
extern int func_0011D8(void);
extern void func_082F58(Effect *effect, int state);
extern void func_12B268(Matrix *out, Matrix *a, Matrix *b);
extern void func_0F5AE0(unsigned int kind, float *position);
extern void func_140610(Object *object, Matrix *turn);
extern void func_0F4AC8(Sprite *sprite, Sprite *from, int flags, float width);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline float Length(Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void SetLength(Vec3 *v, float length)
{
    float k = length / Length(v);

    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
}

static inline float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

static inline void SinCos(float angle, float *sine, float *cosine)
{
    *cosine = cosf(angle);
    *sine = Sqrt(1.0f - *cosine * *cosine);
    if (angle < 0.0f)
        *sine = -*sine;
}

static inline float Ease(float k)
{
    return k * k * 2.0f + 1.0f;
}

static inline void Advance(Oscillator *wave)
{
    float x = wave->x;

    wave->x = wave->cosine * x - wave->sine * wave->y;
    wave->y = wave->cosine * wave->y + wave->sine * x;
}

void func_145D20(Effect *effect)
{
    Swarm *swarm;
    unsigned int step;
    unsigned int j;
    Vec3 position;
    Sprite sprite;

    swarm = effect->swarm;
    for (step = 0; step < 5; step++) {
        unsigned int i;
        float size;
        float timer;
        float k;

        timer = effect->timer - 0.0133333345875144f;
        effect->timer = timer;
        if (timer <= 0.0f) {
            Object *viewer = func_0011D8() ? (Object *)func_0011D8() : &D_0022CD40;
            Vec3 *target = &viewer->position;
            unsigned int i;

            func_082F58(effect, 1);
            for (i = 0; i < swarm->count; i++) {
                Object *object = swarm->orbs[i].object;


                if (swarm->turn)
                    func_12B268((Matrix *)object, (Matrix *)object, swarm->turn);
                Sub(&position, target, &object->position);
                SetLength(&position, 0.30000001192092896f);
                Add(&position, &position, &object->position);
                position.y += 0.30000001192092896f;
                func_0F5AE0(2, &position.x);
                func_140610(object, swarm->turn);
            }
            return;
        }
        k = 1.0f - timer;
        size = k * k * 2.0f + 1.0f;
        swarm->phase += 0.2666666805744171f;
        sprite.phase = swarm->phase;
        for (i = 0; i < swarm->count; i++) {
            Orb *orb = &swarm->orbs[i];
            Object *object = orb->object;
            float radius;
            float sine;
            float cosine;

            orb->angle = WrapAngle(orb->angle + 0.33510324358940125f);
            radius = orb->radius * effect->timer;
            SinCos(orb->angle, &sine, &cosine);
            AddScaled(&sprite.position, &object->position, &orb->up, cosine * radius);
            AddScaled(&sprite.position, &sprite.position, &orb->side, sine * radius);
            Copy(&sprite.normal, &object->up);
            sprite.size = size;
            for (j = 0; j < 4; j++) {
                Advance(&orb->waves[j]);
                sprite.size += orb->waves[j].y;
            }
            func_0F4AC8(&D_003A8CF0[i], &sprite, 0, 0.04000000283122063f);
        }
    }
}
