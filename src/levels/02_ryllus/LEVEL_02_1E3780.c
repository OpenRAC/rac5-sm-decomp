/* RAC5 role
 * Symbol: func_1E3780
 * Name: SteerHeadingAlongObstacle
 * Kind: descriptive
 * Subsystem: Moby / Spring orientation
 * Confidence: high
 * Behavior: Takes the offset from the frame position to a point, brings it
 *   into the space of the object matrix and makes a horizontal unit heading
 *   from it. When a hit was reported it brings the hit normal into the same
 *   space without height. A head-on hit is reported by returning 1, a partial
 *   hit removes the part of the heading that points into the surface and
 *   rescales it, and a normal without horizontal part turns the heading by a
 *   quarter. It then steps the orientation spring with the heading and returns
 *   the head-on flag.
 * Evidence: func_12CA18 builds the inverse matrix, func_12BF68 applies it to
 *   vectors, and func_1E3A78 is the accepted two-axis spring step that also
 *   rebuilds the frame. The two thresholds are the cosines of 170 and 100
 *   degrees. The hit point argument is not used, and the class of the caller
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1E3780; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1E3780 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Heading;

typedef struct {
    float basis[9];
    float spring[4];
} SpringObject;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
} Frame;

typedef struct {
    unsigned char pad00[0x0C];
    float spring[3];
} SpringConfig;

extern float sqrtf(float value);
extern void func_12CA18(float *out, const float *source, int flag);
extern void func_12BF68(Vec3 *out, const float *matrix, const Vec3 *vector);
extern void func_1E3A78(SpringObject *object, Frame *frame, Heading *heading, float *spring);

static __inline__ void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void SetLength2(float *v, float length)
{
    float l = v[0] * v[0] + v[1] * v[1];
    float n;

    if (!(l < 2.384185791015625e-07f)) {
        n = sqrtf(l);
        l = length / n;
        v[0] = l * v[0];
        v[1] = l * v[1];
    }
}

static __inline__ float NormalizeXZ(Vec3 *v, float length)
{
    float l, n;

    v->y = 0.0f;
    l = v->x * v->x + v->z * v->z;
    if (l < 2.384185791015625e-07f)
        return 0.0f;
    n = sqrtf(l);
    l = length / n;
    v->x = l * v->x;
    v->z = l * v->z;
    return n;
}

int func_1E3780(SpringObject *object, Frame *frame, const Vec3 *point,
                SpringConfig *config, int hit, const Vec3 *hitPoint, const Vec3 *normal)
{
    Vec3 direction;
    float heading[2];
    float matrix[12];
    Vec3 n;
    float inverse;
    int opposed;

    Sub(&direction, point, &frame->position);
    func_12CA18(matrix, object->basis, 0);
    func_12BF68(&direction, matrix, &direction);
    inverse = 1.0f / sqrtf(direction.x * direction.x + direction.z * direction.z);
    heading[0] = inverse * direction.x;
    heading[1] = inverse * direction.z;
    opposed = 0;
    if (hit != 0) {
        float length;

        func_12BF68(&n, matrix, normal);
        length = NormalizeXZ(&n, 1.0f);
        if (1.0e-5f < length) {
            float alignment = heading[0] * n.x + heading[1] * n.z;

            if (alignment <= -0.98480773f) {
                opposed = 1;
            } else if (alignment <= -0.17364818f) {
                heading[0] += n.x * -alignment;
                heading[1] += n.z * -alignment;
                SetLength2(heading, 1.0f);
            }
        } else {
            float z = -heading[1];
            heading[1] = heading[0];
            heading[0] = z;
        }
    }

    func_1E3A78(object, frame, (Heading *)heading, config->spring);
    return opposed;
}
