/* RAC5 role
 * Symbol: func_17B930
 * Name: InitializeRandomParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Clears the object's state, sets its scale to 1 and fills one
 *   particle. The velocity is the given direction times a random speed. The
 *   side vector is the unit cross product of the direction with a global axis,
 *   or with the object's own axis when the direction is nearly vertical. Life
 *   and duration are random within the limits of the settings record, and the
 *   stored rate is 1 / (duration * 30). A frame of -1 selects frame 0 after
 *   one call to rand, otherwise the given frame is stored.
 * Evidence: The vector work is an explicit cross product and a normalise
 *   with the usual 2.38e-7 guard, and the 30 factor converts seconds to
 *   frames. The names of the settings fields come from how each pair is used.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x17B930; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x17B930 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 velocity;
    float rate;
    Vec3 side;
    float life;
    signed char frame;
} Particle;

typedef struct {
    float speed_low;
    float speed_high;
    float life_low;
    float life_high;
    float time_low;
    float time_high;
} Settings;

typedef struct {
    char pad_00[0x20];
    Vec3 axis;
    char pad_2C[0x19];
    unsigned char state;
    char pad_46[0x2A];
    float scale;
    char pad_74[3];
    unsigned char alpha;
} Object;

extern Vec3 D_001C01C8;

extern int rand(void);
extern float sqrtf(float x);

static __inline__ float Random(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ void Scale3(Vec3 *r, Vec3 *a, float k)
{
    r->x = k * a->x;
    r->y = k * a->y;
    r->z = k * a->z;
}

static __inline__ void Cross(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

void func_17B930(Object *o, Particle *p, Settings *settings, Vec3 *direction, signed char frame)
{
    float speed;
    float time;

    o->state = 0;
    o->scale = 1.0f;
    speed = RandomRange(settings->speed_low, settings->speed_high);
    Scale3(&p->velocity, direction, speed);
    if (direction->y < 0.95f) {
        Cross(&p->side, &D_001C01C8, direction);
        Normalize(&p->side);
    } else {
        Cross(&p->side, &o->axis, direction);
        Normalize(&p->side);
    }
    p->life = RandomRange(settings->life_low, settings->life_high);
    time = RandomRange(settings->time_low, settings->time_high);
    p->rate = 1.0f / (time * 30.0f);
    if (frame == -1)
        p->frame = rand() % 1;
    else
        p->frame = frame;
    o->alpha = 0x20;
}
