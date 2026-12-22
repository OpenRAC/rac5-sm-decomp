/* RAC5 role
 * Symbol: func_1669B8
 * Name: SteerDropship
 * Kind: descriptive
 * Subsystem: Moby classes / Dropship
 * Confidence: high
 * Behavior: Turns a dropship toward its wanted heading. Each component of
 *   the forward vector follows the heading with a damped spring that runs at
 *   most two steps per frame, and the vector is normalized. When the heading
 *   is clearly to one side, the up vector is rotated around the forward vector
 *   by 0.7 times the bank angle, with the sign that suits the side; otherwise
 *   it eases back to straight up. The right and up vectors are then rebuilt so
 *   that the three axes are perpendicular.
 * Evidence: The caller at LEVEL_01:0x167248 moves a dropship along a route
 *   and passes the ship and its bank angle. func_124208 rotates a vector
 *   around an axis by an angle, and D_001EF29C is the frame time that sets the
 *   number of spring steps. The object's class name comes from that caller;
 *   the fields of the movement record beyond those read here are not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1669B8; one complete USA placement
 */

/* LEVEL_01.REL:0x1669B8 */
extern float D_001EF29C;
extern float sqrtf(float x);
extern void func_124208(float *dst, float *src, float *axis, float angle);

typedef struct {
    char pad00[0x40];
    float heading[3];
    char pad4C[4];
    float forwardVelocity[3];
    char pad5C[4];
    float upVelocity[3];
} Movement;

typedef struct {
    float right[4];
    float up[4];
    float forward[4];
    char pad30[0x24];
    Movement *movement;
} Dropship;

static __inline__ int *MinInt(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *value, float target, float *velocity, float stiffness, float damping, float limit)
{
    int maximum = 2;
    int frames = (int)(D_001EF29C * 59.998802185058594f);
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

static __inline__ void Normalize(float *v)
{
    float length = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float scale;

    if (length < 2.384185791015625e-07f)
        return;
    scale = 1.0f / sqrtf(length);
    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

static __inline__ void Copy(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static __inline__ void Cross(float *r, float *a, float *b)
{
    r[0] = a[1] * b[2] - a[2] * b[1];
    r[1] = a[2] * b[0] - a[0] * b[2];
    r[2] = a[0] * b[1] - a[1] * b[0];
}

void func_1669B8(Dropship *ship, float bank)
{
    Movement *move = ship->movement;
    float up[4];
    float side[3];

    Spring(&ship->forward[0], move->heading[0], &move->forwardVelocity[0], 0.05f, 0.2f, 1000.0f);
    Spring(&ship->forward[1], move->heading[1], &move->forwardVelocity[1], 0.05f, 0.2f, 1000.0f);
    Spring(&ship->forward[2], move->heading[2], &move->forwardVelocity[2], 0.05f, 0.2f, 1000.0f);
    Normalize(ship->forward);

    Copy(up, ship->up);
    Cross(side, ship->forward, move->heading);
    if (side[0] * side[0] + side[1] * side[1] + side[2] * side[2] >= 0.2f) {
        float angle = bank * 0.7f;

        if (side[1] >= 0.0f)
            angle = -angle;
        func_124208(up, ship->up, ship->forward, angle);
    } else {
        Spring(&up[0], 0.0f, &move->upVelocity[0], 0.05f, 0.2f, 1000.0f);
        Spring(&up[1], 1.0f, &move->upVelocity[1], 0.05f, 0.2f, 1000.0f);
        Spring(&up[2], 0.0f, &move->upVelocity[2], 0.05f, 0.2f, 1000.0f);
        Normalize(up);
    }
    Cross(ship->right, up, ship->forward);
    Normalize(ship->right);
    Cross(ship->up, ship->forward, ship->right);
}
