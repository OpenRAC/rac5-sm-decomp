/* RAC5 role
 * Symbol: func_12E438
 * Name: FollowTargetWithSprings
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Asks func_12F648 for the direction and distance to the target,
 *   then moves the body along that direction by a spring-driven speed that
 *   never exceeds the distance. Two more springs turn the forward axis toward
 *   the direction in the horizontal plane, after which the axes are normalized
 *   and rebuilt from the up vector. At the end it probes the world near the
 *   body, corrects the position and calls func_12BCF8 when the probe reports a
 *   contact.
 * Evidence: D_001EE558 and D_001EE568 each keep a stiffness, a damping and a
 *   speed limit, and the number of spring steps comes from D_001C269C at about
 *   60 steps per second, at most 2. Which enemy uses this movement is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x12E438; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x12E438 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSetup;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Body;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0xE];
    float turnX;
    float turnZ;
    char pad24[0xC];
    float speed;
    float speedChange;
} Travel;

extern struct {
    float elapsed;
} D_001C269C;
extern Vec4 D_001EB008;
extern SpringSetup D_001EE558;
extern SpringSetup D_001EE568;
extern float sqrtf(float x);
extern int func_01DFA0(Vec4 *outPoint, Vec4 *outNormal, Vec4 *point, int mask, int value, float radius);
extern int func_12F648(Body *body, Travel *travel, Vec4 *outDirection, float *outLength);
extern void func_12BCF8(Body *body, int kind, int value);

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline int GetSteps(void)
{
    int steps = (int)(D_001C269C.elapsed * 59.998802f);
    int limit = 2;

    return *Min(&steps, &limit);
}

static inline void Step(float *value, float *speed, float target, float stiffness, float damping, float limit)
{
    *speed = (target - *value) * stiffness - *speed * damping;
    if (*speed > limit)
        *speed = limit;
    else if (*speed < -limit)
        *speed = -limit;
    *value += *speed;
}

static inline void Spring(float target, float *value, float *speed, float stiffness, float damping, float limit)
{
    int steps = GetSteps();
    int i;

    for (i = 0; i < steps; i++)
        Step(value, speed, target, stiffness, damping, limit);
}

static inline void MulAdd(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void NormalizeFlat(Vec4 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 2.384185791015625e-07f)
        return;
    length = Sqrt(scale);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
}

void func_12E438(Body *body, Travel *travel)
{
    Vec4 direction;
    Vec4 probe;
    Vec4 normal;
    float length;
    float advance;
    int hit;

    func_12F648(body, travel, &direction, &length);
    Spring(0.7666667f, &travel->speed, &travel->speedChange, D_001EE558.stiffness, D_001EE558.damping, D_001EE558.limit);
    advance = travel->speed < length ? travel->speed : length;
    MulAdd(&body->pos, &body->pos, &direction, advance);
    Spring(direction.x, &body->forward.x, &travel->turnX, D_001EE568.stiffness, D_001EE568.damping, D_001EE568.limit);
    body->forward.y = 0.0f;
    Spring(direction.z, &body->forward.z, &travel->turnZ, D_001EE568.stiffness, D_001EE568.damping, D_001EE568.limit);
    NormalizeFlat(&body->forward);
    Cross(&body->right, &D_001EB008, &body->forward);
    Cross(&body->up, &body->forward, &body->right);
    MulAdd(&probe, &body->pos, &body->up, 0.21457f);
    travel->flags |= 8;
    hit = func_01DFA0(&probe, &normal, &probe, 0x68, 0, 0.5f);
    travel->flags &= 0xFFF7;
    MulAdd(&probe, &probe, &body->up, -0.21457f);
    Copy(&body->pos, &probe);
    if (hit)
        func_12BCF8(body, 10, 0);
}
