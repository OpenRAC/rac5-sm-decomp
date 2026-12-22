/* RAC5 role
 * Symbol: func_0E9728
 * Name: ThrowArcParticles
 * Kind: inferred
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Starts two particles that fly an arc from a point. The direction
 *   is scaled by a speed and disturbed by random amounts, a query looks for a
 *   surface along it, and when the hit is closer than 3 units and lies below
 *   the start the horizontal speed is chosen so that a throw with the given
 *   lift and gravity lands there. Each particle gets a landing height and its
 *   own update function.
 * Evidence: func_01E570 is the contact query with a mask of 40, and
 *   func_0D2138 receives the start, the velocity, a gravity and a color and
 *   returns the new particle. The release function func_0E96B0 and func_0E9608
 *   are stored as the first word of the new particles. What the effect looks
 *   like in the game is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0E9728; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0E9728 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
} Contact;

typedef struct {
    float speed;
    float spread;
    float gravity;
    float lift;
} ArcParams;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    char pad_04[0x5C];
    float floor;
} Particle;

extern int rand(void);
extern float sqrtf(float x);
extern int func_01E570(float distance, float *hit, Contact *contact, Vec3 *origin, Vec3 *direction, unsigned int mask, unsigned int value, unsigned int reject);
extern void func_0E96B0(Particle *particle);
extern void func_0E9608(Particle *particle);
extern Particle *func_0D2138(int list, Vec3 *position, Vec3 *velocity, float size, float gravity, float speed, float lifetime, float angle, float drag, float scale, unsigned int color, int blend, int texture, int layer, int sorted, int frame, int flags);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random(void)
{
    return rand() * 4.656613e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline void Scale(Vec3 *out, Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float k = 1.0f / Sqrt(square);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static inline void SetHorizontalSpeed(Vec3 *v, float speed)
{
    float square = v->x * v->x + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        square = speed / Sqrt(square);
        v->x = square * v->x;
        v->z = square * v->z;
    }
}

void func_0E9728(Vec3 *origin, Vec3 *direction, ArcParams *params, unsigned int *colors)
{
    Vec3 velocity;
    Contact contact;
    Vec3 step;
    Vec3 landing;
    Vec3 offset;
    float distance;
    float drop;
    float time;
    float speed;
    Particle *particle;

    Scale(&velocity, direction, params->speed);
    velocity.x += RandomRange(-params->spread, params->spread);
    velocity.y += RandomRange(-10.0f, -1.0f);
    velocity.z += RandomRange(-params->spread, params->spread);
    Normalize(&velocity);
    if (!func_01E570(params->speed, &distance, &contact, origin, &velocity, 40, 0, 0))
        return;
    if (distance < 3.0f) {
        Scale(&step, &velocity, distance);
        Add(&landing, origin, &step);
        Sub(&offset, &landing, origin);
        drop = -offset.y;
        if (drop > 0.1f) {
            time = (-params->lift - sqrtf(params->lift * params->lift + 2.0f * drop * params->gravity)) / -params->gravity;
            if (time > 0.01f) {
                speed = sqrtf(offset.x * offset.x + offset.z * offset.z) / time;
                velocity.y = params->lift;
                SetHorizontalSpeed(&velocity, speed);
                particle = func_0D2138(1, origin, &velocity, 0.05f, params->gravity, 60.00119400024414f, 0.5000099539756775f, 0.0f, 0.0f, 1.0f, colors[0], 3, 0, 1, 1, 0, 0);
                if (particle) {
                    particle->update = func_0E96B0;
                    particle->floor = landing.y;
                    particle = func_0D2138(0, origin, &velocity, 0.03f, params->gravity, 60.00119400024414f, 0.5000099539756775f, 0.1f, 0.0f, 1.0f, colors[1], 1, 1, 1, 1, 0, 0);
                    if (particle) {
                        particle->update = func_0E9608;
                        particle->floor = landing.y;
                    }
                }
            }
        }
    }
}
