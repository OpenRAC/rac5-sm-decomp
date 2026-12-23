/* RAC5 role
 * Symbol: func_166148
 * Name: AimDropshipGun
 * Kind: descriptive
 * Subsystem: Level objects / Dream sequence drop ship
 * Confidence: medium
 * Behavior: Computes the turn and the tilt of the gun of a drop ship. When
 *   its aim flag is set it takes a point 2.97 units ahead of the ship and 0.4
 *   below it, builds the flat direction to the stored target, and stores a
 *   rotation by the signed angle between that direction and the forward axis,
 *   or the zero vector D_0022CB78 when both are almost parallel. It then asks
 *   func_1668E0 for the gun point and stores a second rotation by an angle
 *   computed from the height difference over the flat distance. Without the
 *   flag both rotations are reset. Returns nothing.
 * Evidence: The activate callback DropshipC::activate at LEVEL_07:0x164C70
 *   installs this function as a handler of its actor class. func_1264F0 builds
 *   a rotation from an axis and an angle and func_014F20 tells the side of a
 *   direction. The second angle uses tanf instead of an arc tangent; whether
 *   that is intended is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x166148; one complete USA placement
 */

/* LEVEL_07.REL:0x166148 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x18];
    Vec4 yaw;
    char pad_28[0x34];
    Vec4 pitch;
    char pad_6C[0x34];
    Vec3 target;
    char pad_AC[0x64];
    unsigned char aiming;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[0x18];
    State *state;
} Actor;

extern Vec3 D_0022CB78;
extern Vec4 D_0022CB88;
extern Vec4 D_0022CBA8;

extern float sqrtf(float x);
extern float acosf(float x);
extern float tanf(float x);
extern float fmodf(float x, float y);
extern int func_014F20(const Vec3 *forward, const Vec3 *direction);
extern void func_1264F0(Vec4 *rotation, float angle, const Vec4 *axis);
extern void func_1668E0(Actor *actor, Vec3 *point);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *to, const Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static inline void Advance(Vec3 *out, const Vec3 *from, const Vec3 *direction, float distance)
{
    out->x = from->x + direction->x * distance;
    out->y = from->y + direction->y * distance;
    out->z = from->z + direction->z * distance;
}

static inline void Move(Vec3 *v, const Vec3 *direction, float distance)
{
    v->x += direction->x * distance;
    v->y += direction->y * distance;
    v->z += direction->z * distance;
}

static inline void NormalizeFlat(Vec3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (scale < 2.384185791015625e-7f) {
        return;
    }
    length = Sqrt(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static inline void SubtractFlat(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline float DotFlat(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline float WrapAngle(float angle)
{
    float wrapped = fmodf(angle, 6.2831855f);

    if (wrapped < -3.1415927f) {
        wrapped += 6.2831855f;
    } else if (wrapped >= 3.1415927f) {
        wrapped -= 6.2831855f;
    }
    return wrapped;
}

void func_166148(Actor *actor)
{
    State *state = actor->state;

    if (state->aiming) {
        Vec3 direction;
        Vec3 point;
        float cosine;
        float angle;
        float height;
        float distance;
        float pitch;

        Advance(&point, &actor->position.v, &actor->forward.v, 2.97f);
        Move(&point, &actor->up.v, -0.4f);
        SubtractFlat(&direction, &state->target, &point);
        NormalizeFlat(&direction);
        direction.y = 0.0f;
        cosine = DotFlat(&direction, &actor->forward.v);
        angle = acosf(cosine);
        if (!func_014F20(&actor->forward.v, &direction)) {
            angle = -angle;
        }
        if (cosine >= 0.99f || cosine <= -0.99f) {
            Copy(&state->yaw.v, &D_0022CB78);
        } else {
            func_1264F0(&state->yaw, angle, &D_0022CB88);
        }
        func_1668E0(actor, &point);
        SubtractFlat(&direction, &state->target, &point);
        height = fabsf(point.y - state->target.y);
        distance = Sqrt(direction.x * direction.x + direction.z * direction.z);
        pitch = WrapAngle(tanf(height / distance));
        func_1264F0(&state->pitch, pitch, &D_0022CBA8);
    } else {
        Copy(&state->yaw.v, &D_0022CB78);
        Copy(&state->pitch.v, &D_0022CB78);
    }
}
