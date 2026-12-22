/* RAC5 role
 * Symbol: func_16FD90
 * Name: EmitThrusterExhaust
 * Kind: inferred
 * Subsystem: Particles / Object effect
 * Confidence: medium
 * Behavior: Takes the attachment point stored in the record of the object
 *   and a second point 0.292 units beside it, and brings both into world
 *   space. At each point it emits one short-lived particle in a random
 *   direction, with twice the velocity of the object subtracted, and one white
 *   particle with a random size of up to 0.2.
 * Evidence: func_1044F0 transforms a point by the object, func_0CB880 emits
 *   a particle with a direction and func_0CB760 one without. The random
 *   directions are unit vectors made from rand, cosf and sqrtf. That the two
 *   points are exhausts is only a guess from the particles leaving against the
 *   motion; the class of the object is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16FD90; one complete USA placement
 */

/* LEVEL_16.REL:0x16FD90 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x34];
    Vec3 offset;
} Attachment;

typedef struct {
    char pad00[0x20];
    Vec3 velocity;
    char pad2C[0x58 - 0x2C];
    Attachment *attachment;
} Object;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_1044F0(void *out, Object *object, void *in);
extern void func_0CB880(int type, Vec4 *position, Vec3 *direction, float f0, float f1, float f2, unsigned int c0, unsigned int c1,
                        float f3, float f4, int a, float f5, int b, int c);
extern void func_0CB760(int type, Vec4 *position, unsigned int color, float size, float delay, float rate, int a, int b, int c,
                        unsigned int mask);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void Set(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle, cosine, sine, radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void EmitSmoke(Vec4 *position)
{
    func_0CB760(0, position, 0xFFFFFFFF, RandomRange(0.0f, 0.20000000298023224f), 0.0f, 0.017000000923871994f, 0xFF, 7, 0, 0xFFFFFFFF);
}

void func_16FD90(Object *object)
{
    Vec4 first;
    Vec4 second;
    Vec4 step;
    Vec3 direction;

    Copy(&first, &object->attachment->offset);
    Set(&step, 0.2919999957084656f, 0.0f, 0.0f, 0.0f);
    Add(&second, &first, &step);
    func_1044F0(&first, object, &first);
    func_1044F0(&second, object, &second);
    RandomDirection(&direction);
    AddScaled(&direction, &direction, &object->velocity, -2.0f);
    func_0CB880(1, &first, &direction, 0.029999999329447746f, 0.5f, 0.009999999776482582f, 0xFF2085E3, 0x00FFFFFF, 0.003000000026077032f,
                0.30000001192092896f, 0, 1.0f, 3, 0);
    EmitSmoke(&first);
    RandomDirection(&direction);
    AddScaled(&direction, &direction, &object->velocity, -2.0f);
    func_0CB880(1, &second, &direction, 0.029999999329447746f, 0.5f, 0.009999999776482582f, 0xFF2085E3, 0x00FFFFFF, 0.003000000026077032f,
                0.30000001192092896f, 0, 1.0f, 3, 0);
    EmitSmoke(&second);
}
