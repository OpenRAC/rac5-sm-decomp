/* RAC5 role
 * Symbol: func_16C130
 * Name: DSC_Laser::update
 * Kind: inferred
 * Subsystem: Boss / Laser
 * Confidence: high
 * Behavior: Runs one frame of a laser beam. While the beam starts, its end
 *   moves from the target of the owner to the stored point. While it burns, a
 *   ray is cast from the source and the end is put on the first obstacle, with
 *   an impact effect and, every second frame on level ground, two bursts. When
 *   it ends, the four trails fade out. The trails are turned and ten sparks
 *   are drawn at the source each frame until the beam is removed.
 * Evidence: The class callback name DSC_Laser::update is recorded for this
 *   address. LEVEL_07_16C830 creates the same record with four trails and the
 *   mode byte, func_1668E0 gives the source point, and func_0213A0 is the ray
 *   test.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x16D460
 */

/* LEVEL_07.REL:0x16D460 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 normal;
    char pad_0C[8];
    int material;
    char pad_18[8];
} Contact;

typedef struct {
    char pad_00[0x28];
    unsigned int color;
    char pad_2C[0xC];
} Trail;

typedef struct {
    Trail trails[4];
    void *owner;
    int value;
    int sound;
    unsigned char kind;
} Link;

typedef struct {
    char pad_00[0x10];
    Vec3 tail;
    char pad_1C[4];
    Vec3 center;
    char pad_2C[4];
    Vec3 aim;
    char pad_3C[9];
    unsigned char mode;
    unsigned char state;
    char pad_47[0x58 - 0x47];
    Link *link;
    char pad_5C[0x14];
    float progress;
} Laser;

typedef struct {
    const char *particle;
    const char *motion;
    const Vec3 *position;
    const Vec3 *direction;
    const Vec3 *up;
    void *owner;
} Burst;

extern unsigned int D_0020A774;
typedef struct {
    unsigned int frame;
} Clock;

extern Clock D_002082B8;
extern unsigned int D_0021BA2C;
extern void *D_0021BA30;
extern void *D_0021BAE8;
extern const char D_0021BAC8[];
extern const char D_0021BB60[];
extern const char D_0021BB80[];
extern const Vec3 D_0022CB98;
extern const Vec3 D_0022CBA8;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_0213A0(float length, float *distance, Contact *contact, const Vec3 *from, const Vec3 *direction, unsigned int mask, unsigned int value, unsigned int reject);
extern void func_07E7F0(Laser *laser, int notify);
extern void func_09DFE0(const Vec3 *position, unsigned int flags, float width, float height, unsigned int color, float cosine, float sine, int b);
extern void func_0F0730(unsigned int index, const Vec3 *position);
extern unsigned int func_124248(unsigned int a, unsigned int b, float t);
extern void func_1668E0(void *owner, Vec3 *aim);
extern void func_1EE678(void *emitter, Burst *burst, int count, float a, float b);
extern void func_1FE260(Trail *trail);
extern void func_1FE2F0(Trail *trail, float step);

static __inline__ float RandomFloat(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    return low + (high - low) * RandomFloat();
}

static __inline__ float Vary(float base, float spread)
{
    return base + spread * RandomFloat();
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *base, const Vec3 *step, float scale)
{
    float x = step->x * scale;
    float y = step->y * scale;
    float z = step->z * scale;

    out->x = base->x + x;
    out->y = base->y + y;
    out->z = base->z + z;
}

static __inline__ void Move(Vec3 *v, const Vec3 *step, float scale)
{
    float x = v->x + step->x * scale;
    float y = v->y + step->y * scale;
    float z = v->z + step->z * scale;

    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float result;

    if (square < 2.384185791015625e-07f) {
        result = 0.0f;
    } else {
        float length = sqrtf(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
        result = length;
    }
    return result;
}

static __inline__ int IsNear(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

static __inline__ float Advance(Laser *laser, float step)
{
    laser->progress += step;
    if (laser->progress > 1.0f)
        laser->progress = 1.0f;
    return laser->progress;
}

static __inline__ void SetAlpha(Link *link, int alpha)
{
    unsigned int i;

    for (i = 0; i < 4; i++)
        link->trails[i].color = (link->trails[i].color & 0xFFFFFF) | alpha << 24;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void Spark(const Vec3 *position, unsigned int color, float size)
{
    float angle = RandomRange(-3.1415927f, 3.1415927f);
    unsigned int flags;
    float cosine;

    D_0020A774 = 0xFFFFFFFF;
    flags = D_0021BA2C;
    cosine = cosf(angle);
    func_09DFE0(position, flags, size, size, color, cosine, SineFromCosine(angle, cosine), 0);
}

void func_16C130(Laser *laser)
{
    Link *link = laser->link;
    Vec3 *tail = &laser->tail;
    Vec3 *aim = &laser->aim;
    int spin = 1;
    int sparks = 1;

    if (laser->mode == 0) {
        float t;

        func_1668E0(link->owner, aim);
        Advance(laser, (0.04444444552063942f * 30.0f / 25.0f));
        t = laser->progress;
        tail->x = (laser->center.x - laser->aim.x) * t + laser->aim.x;
        tail->y = (laser->center.y - laser->aim.y) * t + laser->aim.y;
        tail->z = (laser->center.z - laser->aim.z) * t + laser->aim.z;
        if (laser->progress == 1.0f) {
            laser->progress = 0.0f;
            if (link->kind != 0)
                laser->mode = 1;
            else
                laser->mode = 2;
        }
    } else if (laser->mode == 1) {
        Vec3 direction;
        Contact contact;
        float distance;
        float length;

        func_1668E0(link->owner, aim);
        Subtract(&direction, tail, aim);
        length = Normalize(&direction) + 3.0f;
        if (func_0213A0(length, &distance, &contact, aim, &direction, 0x828, 0, 0)) {
            AddScaled(tail, aim, &direction, distance);
            if ((D_002082B8.frame & 3) == 0)
                func_0F0730(0x1A, tail);
            if (contact.material == 1 && (unsigned char)IsNear(contact.normal.y, 1.0f) && (D_002082B8.frame & 1) == 0) {
                Burst burst;

                burst.particle = D_0021BAC8;
                burst.motion = D_0021BB80;
                burst.position = tail;
                burst.direction = &D_0022CBA8;
                burst.up = &D_0022CB98;
                burst.owner = 0;
                func_1EE678(D_0021BA30, &burst, 1, 0.0f, 0.0f);
                burst.particle = D_0021BB60;
                func_1EE678(D_0021BAE8, &burst, 1, 0.0f, 0.0f);
            }
            Move(tail, &direction, distance * 0.1f);
        } else {
            AddScaled(tail, aim, &direction, length + 10.0f);
        }
    } else if (laser->mode == 2) {
        spin = 0;
        sparks = 0;
        Advance(laser, (0.06666667f * STEP));
        SetAlpha(link, (int)(laser->progress * -255.0f) + 255);
        if (laser->progress == 1.0f)
            laser->state = 3;
    }
    if (laser->state == 0) {
        if (sparks) {
            unsigned int i;

            for (i = 0; i < 10; i++) {
                float size = Vary(0.1f, 1.1f);
                unsigned int color = func_124248(0xFFFFFFFF, 0xFFFFFFFF, RandomRange(0.0f, 1.0f));

                Spark(&laser->aim, color, size);
            }
        }
        if (spin) {
            func_1FE2F0(&link->trails[0], -(0.5f * STEP));
            func_1FE2F0(&link->trails[1], -(0.5f * STEP));
            func_1FE2F0(&link->trails[2], -(0.5f * STEP));
            func_1FE2F0(&link->trails[3], -(0.5f * STEP));
        }
    } else if (laser->state == 3) {
        func_1FE260(&link->trails[0]);
        func_1FE260(&link->trails[1]);
        func_1FE260(&link->trails[2]);
        func_1FE260(&link->trails[3]);
        func_07E7F0(laser, 0);
    }
}
