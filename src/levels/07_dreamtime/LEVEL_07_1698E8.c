/* RAC5 role
 * Symbol: func_1698E8
 * Name: AimBeamEndPoint
 * Kind: inferred
 * Subsystem: Effects / Beam
 * Confidence: medium
 * Behavior: Sets the end point of a beam record. The point takes its X from
 *   the source object at 0x70, the fixed height 26 as Y and the Z of the
 *   source position. A ray from the beam origin at 0xCC to that point is then
 *   tested against the level, and when something is hit the end point is moved
 *   back to the hit. Returns nothing.
 * Evidence: func_0213A0 is the mesh contact query and returns the hit
 *   distance through its second argument; the direction is normalized before
 *   the call and its length is the ray length. Which object the source record
 *   belongs to is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1698E8; one complete USA placement
 */

/* LEVEL_07.REL:0x1698E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 normal;
    unsigned int surface;
    const void *object;
    int hitKind;
} Contact;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x34];
    float targetX;
} Source;

typedef struct {
    char pad00[0xA0];
    Vec3 target;
    char padAC[0x20];
    Vec3 origin;
} Beam;

extern float sqrtf(float x);
extern int func_0213A0(float distance, float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction,
                       unsigned int filterMask, unsigned int filterValue, unsigned int rejectFlags);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Normalize(Vec3 *out, const Vec3 *in)
{
    float length2 = Dot(in, in);
    float length;

    if (length2 < 2.384185791015625e-07f) {
        return 0.0f;
    }
    length = sqrtf(length2);
    Scale(out, in, 1.0f / length);
    return length;
}

void func_1698E8(Source *source, Beam *beam)
{
    Vec3 start;
    Vec3 direction;
    Contact contact;
    float t;
    float length;
    Vec3 *target = &beam->target;

    target->x = source->targetX;
    target->y = 26.0f;
    target->z = source->position.z;
    Copy(&start, &beam->origin);
    Subtract(&direction, target, &start);
    length = Normalize(&direction, &direction);
    t = 0.0f;
    if (func_0213A0(length, &t, &contact, &start, &direction, 0x868, 0, 0)) {
        AddScaled(target, &start, &direction, t);
    }
}
