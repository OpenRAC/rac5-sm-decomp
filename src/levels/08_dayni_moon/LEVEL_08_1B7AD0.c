/* RAC5 role
 * Symbol: func_1B7AD0
 * Name: BounceFallingObject
 * Kind: descriptive
 * Subsystem: Physics / Bounce
 * Confidence: high
 * Behavior: Handles a ground bounce of a motion record. It returns 0 while
 *   the vertical speed is upward, and 1 when the fall is slower than 0.04 and
 *   the horizontal speed is below 1, which means at rest. Otherwise it scales
 *   the horizontal velocity by the friction value, turns it by a random part
 *   of up to 0.8 of the speed to one side, changes the spin at random, stores
 *   the sideways direction as the spin axis, and reverses the vertical speed
 *   times the bounce value.
 * Evidence: The caller LEVEL_08_1B7E10 stops the object when the result is
 *   nonzero. D_002704C8 holds the two loss factors at offsets 0xC and 0x10;
 *   the names bounce and friction come from how they are used.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B7AD0; one complete USA placement
 */

/* LEVEL_08.REL:0x1B7AD0 */
typedef struct {
    float x;
    float y;
    float z;
    float pad0C;
    float axisX;
    float axisY;
    float axisZ;
    float spin;
} Motion;

typedef struct {
    char pad00[0x58];
    Motion *motion;
} Object;

typedef struct {
    float pad00[3];
    float bounce;
    float friction;
} Tuning;

typedef struct {
    float x;
    float z;
} Vec2;

extern Tuning D_002704C8;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void ScaleXZ(Motion *m, float s)
{
    m->x = m->x * s;
    m->z = m->z * s;
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656612873e-10f;
}

static __inline__ float RandomRange(float base, float range)
{
    return Random01() * range + base;
}

int func_1B7AD0(Object *o)
{
    Motion *m = o->motion;
    Vec2 side;
    float speed;
    float length2;
    float scale;
    float turn;
    float keep;
    float push;

    if (m->y > 0.0f)
        return 0;
    if (m->y < 0.0f && m->y >= -0.040000003f && m->x * m->x + m->z * m->z < 1.0f)
        return 1;
    ScaleXZ(m, D_002704C8.friction);
    side.x = m->z;
    side.z = -m->x;
    speed = sqrtf(m->x * m->x + m->z * m->z);
    length2 = side.x * side.x + side.z * side.z;
    if (length2 > 9.9999994e-11f) {
        scale = 1.0f / sqrtf(length2);
        side.x = side.x * scale;
        side.z = side.z * scale;
        turn = RandomRange(-0.8f, 1.6f);
        keep = 1.0f - fabsf(turn);
        m->x = m->x * keep;
        m->z = m->z * keep;
        push = speed * turn;
        m->x = m->x + side.x * push;
        m->z = m->z + side.z * push;
        if (speed <= 0.01f || 0.62831855f <= fabsf(m->spin))
            m->spin = m->spin * 0.3f;
        else
            m->spin *= RandomRange(0.3f, 1.4000000953674316f);
        if (Random01() < 0.3f)
            m->spin = -m->spin;
        m->axisX = side.x;
        m->axisZ = side.z;
        m->axisY = 0.0f;
    } else {
        m->spin = 0.0f;
    }
    m->y = m->y * -D_002704C8.bounce;
    return 0;
}
