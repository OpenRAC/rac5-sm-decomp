/* RAC5 role
 * Symbol: func_0305C0
 * Name: StepWalkerTowardTarget
 * Kind: inferred
 * Subsystem: Path walking / Movement
 * Confidence: medium
 * Behavior: Moves a walking actor one step. It asks for the current target
 *   point, takes the flat direction to it, and uses that direction as the
 *   heading when the heading is empty. It eases the walk speed toward the
 *   tuned speed, returns 0 when the target is within reach of one step, and
 *   otherwise moves the position along the heading, keeps it inside the actor
 *   volume and tests the ground. It returns 4 when a small drop starts a fall,
 *   2 when the step was blocked, 1 for a normal step, or the result of the
 *   jump check.
 * Evidence: func_02F888 gives the path point, func_084E90 clamps the
 *   position to a volume, func_0142C8 tests the position against the ground,
 *   func_013850 turns the stored heading and func_0319E8 is the jump check
 *   that sets state 2. The meaning of the bits of the flags argument is taken
 *   from their use here only.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0305C0; one complete USA placement
 */

/* LEVEL_10.REL:0x0305C0 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct { u8 value; } Flag;
typedef struct { float x, z; } Vec2;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec2 position;
    Vec2 heading;
    void *volume;
    char pad14[4];
    void *obstacles;
    float speed;
    float speed_rate;
    float fall;
    u8 tick;
    u8 state;
    u8 gravity;
} Walker;

typedef struct {
    float stiffness;
    float damping;
    float limit;
    float turn[3];
    float speed;
    char pad1C[4];
    float jump;
    float drop;
} Tuning;

extern float D_001F829C;
extern float sqrtf(float);
extern float fabsf(float);
extern void *memset(void *, int, u32);
extern int func_02F888(Walker *, Vec2 *, Vec4 *);
extern int func_084E90(void *, Vec4 *);
extern int func_0142C8(Vec4 *, float *, int, float);
extern void func_0319C8(Walker *, Vec3 *, Vec4 *, Vec2 *);
extern int func_0319E8(Walker *, Vec4 *, Vec3 *, Tuning *, u32);
extern void func_013850(Vec2 *, Vec2 *, Vec2 *, float *);

static inline int *MinRef(int *a, int *b)
{
    if (*a < *b)
        return a;
    return b;
}

static inline int Steps(void)
{
    int n = (int)(D_001F829C * 59.998802f);
    int max = 2;

    return *MinRef(&n, &max);
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int n = Steps();
    int i;

    for (i = 0; i < n; i++) {
        *rate = (target - *value) * stiffness - *rate * damping;
        if (*rate > limit)
            *rate = limit;
        else if (*rate < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline u8 IsZero(float x)
{
    Flag zero;

    zero.value = fabsf(x) <= 1e-5f;
    return zero.value;
}

/* Make a flat direction a unit vector and return its former length. */
static inline float Normalize(Vec3 *v)
{
    float d = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (d < 2.3841858e-07f)
        return v->y;
    length = sqrtf(d);
    d = one / length;
    v->x = d * v->x;
    v->z = d * v->z;
    return length;
}

static inline void ClearVec2(Vec2 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void Flatten(Vec2 *out, const Vec3 *v)
{
    Vec2 flat;

    ClearVec2(&flat);
    flat.x = v->x;
    flat.z = v->z;
    *out = flat;
}

int func_0305C0(Walker *walker, Vec4 *position, Vec2 *heading, Tuning *tuning, u32 flags)
{
    Vec2 target;
    Vec3 delta;
    Vec2 flat;
    Vec4 old;
    Vec2 direction;
    float ground;
    float length;
    float speed;
    float height;
    int inside;
    int free;

    free = func_02F888(walker, &target, position);
    delta.x = target.x - position->x;
    delta.y = 0.0f;
    delta.z = target.z - position->z;
    length = Normalize(&delta);
    if (IsZero(heading->x) && IsZero(heading->z)) {
        heading->x = delta.x;
        heading->z = delta.z;
    }
    Spring(&walker->speed, &walker->speed_rate, tuning->speed, tuning->stiffness, tuning->damping, tuning->limit);
    speed = walker->speed;
    if (free && length <= speed + 0.15f) {
        flat.x = position->x;
        flat.z = position->z;
        position->x = walker->position.x;
        position->z = walker->position.z;
        if (((flags ^ 1) & 1) && walker->volume)
            func_084E90(walker->volume, position);
        if (walker->state != 3 && !func_0142C8(position, 0, 1, 0.2f)) {
            position->x = flat.x;
            position->z = flat.z;
        }
        return 0;
    }
    inside = 1;
    old.x = position->x;
    old.y = position->y;
    old.z = position->z;
    old.w = position->w;
    position->x += heading->x * speed;
    position->z += heading->z * speed;
    if (((flags ^ 1) & 1) && walker->volume)
        inside = func_084E90(walker->volume, position);
    if (walker->state != 3 && !func_0142C8(position, &ground, 1, 0.2f)) {
        position->x = old.x;
        position->y = old.y;
        position->z = old.z;
        position->w = old.w;
        height = old.y - ground;
        if (walker->gravity && height > 0.0f && height < tuning->drop) {
            walker->fall = 0.0f;
            walker->state = 1;
            return 4;
        }
        return 2;
    }
    if (walker->obstacles && !(flags & 2))
        func_0319C8(walker, &delta, position, &target);
    Flatten(&direction, &delta);
    flat = direction;
    func_013850(heading, &walker->heading, &flat, tuning->turn);
    if (!inside)
        return 2;
    if (!walker->gravity)
        return 1;
    if (!(tuning->jump > 0.0f))
        return 1;
    return func_0319E8(walker, position, &delta, tuning, flags);
}
