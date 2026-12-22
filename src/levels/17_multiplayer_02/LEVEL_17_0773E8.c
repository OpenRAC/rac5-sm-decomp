/* RAC5 role
 * Symbol: func_0773E8
 * Name: RandomPointInEmitterShape
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: high
 * Behavior: Picks a random point in the unit volume chosen by the emitter's
 *   shape byte: a box from -1 to 1, a ball given by radius and two angles, or
 *   a cylinder around the Y axis. Transforms the point by the emitter's matrix
 *   at +4 and stores the world position through the second argument. Other
 *   shape values transform an unset point.
 * Evidence: The random values come from rand scaled to 0..1, with sinf and
 *   cosf for the two round shapes, and func_103B00 multiplies a vector by a
 *   4x4 matrix and adds its translation. The emitter type name is inferred
 *   from this use.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0773E8; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0773E8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mat4 {
    float m[16];
} Mat4;

typedef struct Emitter {
    char pad00[4];
    Mat4 matrix;
    char pad44[0x44];
    unsigned char shape;
} Emitter;

extern int rand(void);
extern float sinf(float x);
extern float cosf(float x);
extern void func_103B00(Vec3 *dst, const Mat4 *mat, const Vec3 *v);

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void func_0773E8(Emitter *e, Vec3 *dst)
{
    Vec3 v;

    switch (e->shape) {
    case 0:
        v.x = RandRange(-1.0f, 1.0f);
        v.y = RandRange(-1.0f, 1.0f);
        v.z = RandRange(-1.0f, 1.0f);
        break;
    case 1: {
        float r = RandRange(0.0f, 1.0f);
        float az = RandRange(0.0f, 6.2831855f);
        float pol = RandRange(0.0f, 3.1415927f);
        float s = sinf(pol);

        v.x = r * cosf(az) * s;
        v.y = r * cosf(pol);
        v.z = r * sinf(az) * s;
        break;
    }
    case 2: {
        float r = RandRange(0.0f, 1.0f);
        float az = RandRange(0.0f, 6.2831855f);

        v.x = r * cosf(az);
        v.y = RandRange(-1.0f, 1.0f);
        v.z = r * sinf(az);
        break;
    }
    }
    func_103B00(dst, &e->matrix, &v);
}
