/* RAC5 role
 * Symbol: func_1547C0
 * Name: StartBurstInRandomDirection
 * Kind: inferred
 * Subsystem: Effects / Burst
 * Confidence: medium
 * Behavior: Picks a uniformly random angle between minus pi and pi, turns it
 *   into a horizontal unit direction and builds the matching up and left axes.
 *   It then calls func_153FC0 with the two given pointers, the fixed origin
 *   D_00217E58 and the three axes.
 * Evidence: func_127598 is the look-at helper that fills up and left from a
 *   forward vector, and rand and cosf supply the direction. What func_153FC0
 *   starts with these axes is still unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1547C0; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1547C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 up;
    Vec3 left;
    Vec3 forward;
} Axes;

extern Vec3 D_00217E58;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_127598(Vec3 *up, Vec3 *left, const Vec3 *forward);
extern void func_153FC0(void *owner, void *settings, Vec3 *origin, Vec3 *up, Vec3 *left, Vec3 *forward);

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;
    return Random() * range + low;
}

static __inline__ float SinFromCos(float angle, float cosine)
{
    float square = 1.0f - cosine * cosine;
    float sine = sqrtf(square);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void AngleToDirection(Vec3 *out, float angle)
{
    float cosine;

    out->y = 0.0f;
    cosine = cosf(angle);
    out->x = SinFromCos(angle, cosine);
    out->z = cosine;
}

static __inline__ void AxesFromForward(Axes *axes, const Vec3 *forward)
{
    func_127598(&axes->up, &axes->left, forward);
    axes->forward.x = forward->x;
    axes->forward.y = forward->y;
    axes->forward.z = forward->z;
}

void func_1547C0(void *owner, void *settings)
{
    Vec3 direction;
    Axes axes;

    AngleToDirection(&direction, RandomRange(-3.1415927f, 3.1415927f));
    AxesFromForward(&axes, &direction);
    func_153FC0(owner, settings, &D_00217E58, &axes.up, &axes.left, &axes.forward);
}
