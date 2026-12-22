/* RAC5 role
 * Symbol: func_046370
 * Name: TurnHeadingOnSurface
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Turns the heading vector of the player toward its target heading
 *   for a given up vector. Unit copies of both vectors are taken, with the
 *   forward vector as a substitute for a zero one, and the angle between them
 *   is measured; when it is very small or the stick is released the spring
 *   speeds are cleared and the angle is returned. Otherwise the turn gain and
 *   an angular spring are advanced one or two steps, the heading is rotated by
 *   the result, its part along the up vector is removed, it is normalized, and
 *   the angle left is returned.
 * Evidence: func_0E9578 measures the angle and func_0EAF30 rotates the
 *   heading; both springs use the frame time D_00143F04 with at most two
 *   steps, as in the level 1 function at 0x48948, which works in the
 *   horizontal plane. The meaning of the side value stored at 0x274 is not
 *   established beyond its formula, the vertical part of the cross product.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x046370, LEVEL_21.REL + 0x046370; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x046370 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad000[0x20];
    Vec4 forward;
    char pad030[0x1D0];
    Vec4 heading;
    Vec4 target;
    float turn_rate;
    char pad224[0x0C];
    float turn_stiffness;
    float turn_damping;
    float turn_limit;
    char pad23C[0x18];
    float gain;
    char pad258[4];
    float gain_rate;
    float gain_stiffness;
    float gain_damping;
    float gain_limit;
    float stick;
    char pad270[4];
    float side;
} Player;

extern float D_00143F04;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float func_0E9578(const Vec4 *a, const Vec4 *b, int normalized);
extern unsigned int func_13FF70(float x);
extern void func_0EAF30(Vec4 *out, Vec4 *vector, const Vec4 *other, float angle);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Scale(Vec4 *out, const Vec4 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Subtract(Vec4 *v, const Vec4 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void GetDirection(Vec4 *out, const Vec4 *v, const Vec4 *fallback)
{
    float square = LengthSquared(v);

    if (square < 2.384185791015625e-07f) {
        Copy(out, fallback);
    } else {
        float length = Sqrt(square);
        float k = 1.0f / length;

        out->x = k * v->x;
        out->y = k * v->y;
        out->z = k * v->z;
    }
}

static inline void NormalizeSafe(Vec4 *v)
{
    float square = LengthSquared(v);
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Offset(Vec4 *out, const Vec4 *v, float d)
{
    out->x = v->x + d;
    out->y = v->y + d;
    out->z = v->z + d;
    out->w = 0.0f;
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline const unsigned int *MinUnsigned(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_00143F04 * 59.998802185058594f);
    int most = 2;
    int count = *Min(&steps, &most);
    int i;
    float next;

    for (i = 0; i < count; i++) {
        next = (target - *value) * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline void WrapAngle(float *angle)
{
    if (*angle > 3.1415927410125732f)
        *angle -= 6.2831854820251465f;
    else if (*angle < -3.1415927410125732f)
        *angle += 6.2831854820251465f;
}

static inline void SpringAngle(float *angle, float *rate, float target, float stiffness, float damping, float limit)
{
    unsigned int steps = func_13FF70(D_00143F04 * 59.998802185058594f);
    unsigned int most = 2;
    unsigned int count = *MinUnsigned(&steps, &most);
    unsigned int i;
    float next;

    for (i = 0; i < count; i++) {
        next = target - *angle;
        WrapAngle(&next);
        next = next * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *angle += *rate;
        WrapAngle(angle);
    }
}

float func_046370(Player *player, Vec4 *up)
{
    Vec4 heading;
    Vec4 target;
    Vec4 away;
    Vec4 part;
    Vec4 *from;
    float angle;
    float distance;
    float gain;
    float turned;

    GetDirection(&heading, &player->heading, &player->forward);
    GetDirection(&target, &player->target, &player->forward);
    angle = func_0E9578(&heading, &target, 1);
    from = &player->heading;
    distance = fabsf(angle);
    if (distance < 0.017000000923871994f || player->stick <= 9.999999747378752e-05f) {
        player->gain_rate = 0.0f;
        player->turn_rate = 0.0f;
        return angle;
    }
    if (distance > 3.1241393089294434f) {
        Offset(&away, &player->heading, 0.0010000000474974513f);
        from = &away;
    }
    player->side = -(player->heading.x * player->target.z - player->heading.z * player->target.x);
    gain = 1.0f;
    if (player->stick < 1.0f) {
        gain = 0.10000000149011612f;
        if (distance > 1.5707963705062866f)
            gain = 0.30000001192092896f;
    }
    Spring(&player->gain, &player->gain_rate, gain, player->gain_stiffness, player->gain_damping, player->gain_limit);
    turned = 0.0f;
    gain = player->gain;
    SpringAngle(&turned, &player->turn_rate, angle, gain * player->turn_stiffness, player->turn_damping, player->turn_limit);
    func_0EAF30(&player->heading, from, &player->target, turned);
    Scale(&part, up, Dot(&player->heading, up));
    Subtract(&player->heading, &part);
    player->heading.w = 0.0f;
    NormalizeSafe(&player->heading);
    return distance - fabsf(turned);
}
