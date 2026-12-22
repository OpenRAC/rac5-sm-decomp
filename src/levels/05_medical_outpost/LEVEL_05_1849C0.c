/* RAC5 role
 * Symbol: func_1849C0
 * Name: WanderParticle_Update
 * Kind: descriptive
 * Subsystem: Medical Outpost / Particles
 * Confidence: medium
 * Behavior: Moves a wandering particle by one frame. When its timer has run
 *   out it builds a new unit direction from the heading plus random parts of
 *   the two side axes and sets the timer to a random value up to 0.3 seconds.
 *   Each frame it lowers the timer, adds the wander direction to the heading
 *   and eases it, normalizes it, rebuilds the two side axes with cross
 *   products from the vector at D_00206D88, and moves the position 0.15 along
 *   the heading.
 * Evidence: The record holds five vectors and a timer that falls by 1/30.
 *   The random values come from rand and the axes from two cross products. The
 *   X part of the new direction uses the first random value twice, so only Y
 *   and Z use the second one.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1849C0; one complete USA placement
 */

/* LEVEL_05.REL:0x1849C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 side;
    Vec3 up;
    Vec3 heading;
    Vec3 position;
    Vec3 wander;
    float timer;
} Particle;

extern Vec3 D_00206D88;

extern int rand(void);
extern float sqrtf(float x);

static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.6566129e-10f * range + low;
}

static __inline__ void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(Vec3 *v, Vec3 *by)
{
    v->x += by->x;
    v->y += by->y;
    v->z += by->z;
}

static __inline__ void AddScaled(Vec3 *v, Vec3 *by, float scale)
{
    v->x += by->x * scale;
    v->y += by->y * scale;
    v->z += by->z * scale;
}

static __inline__ float Length2(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(Length2(v));
}

static __inline__ void Scale(Vec3 *v, float by)
{
    v->x = by * v->x;
    v->y = by * v->y;
    v->z = by * v->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float by = 1.0f / Length(v);

    Scale(v, by);
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Lerp(float from, float to, float part)
{
    return (to - from) * part + from;
}

static __inline__ void Turn(Vec3 *heading, Vec3 *old, Particle *particle)
{
    heading->x = Lerp(old->x, particle->wander.x, 0.10000001f);
    heading->y = Lerp(old->y, particle->wander.y, 0.10000001f);
    heading->z = Lerp(old->z, particle->wander.z, 0.10000001f);
}

void func_1849C0(Particle *particle)
{
    float offset[2];
    Vec3 old;

    if (particle->timer <= 0.0f) {
        offset[0] = RandRange(-0.5f, 0.5f);
        offset[1] = RandRange(-0.5f, 0.5f);
        particle->wander.x = particle->heading.x + particle->side.x * offset[0] + particle->up.x * offset[0];
        particle->wander.y = particle->heading.y + particle->side.y * offset[0] + particle->up.y * offset[1];
        particle->wander.z = particle->heading.z + particle->side.z * offset[0] + particle->up.z * offset[1];
        Normalize(&particle->wander);
        particle->timer = RandRange(0.0f, 0.3f);
    }
    particle->timer -= 0.033333335f;
    Add(&particle->heading, &particle->wander);
    Copy(&old, &particle->heading);
    Turn(&particle->heading, &old, particle);
    Normalize(&particle->heading);
    Cross(&particle->side, &D_00206D88, &particle->heading);
    Normalize(&particle->side);
    Cross(&particle->up, &particle->heading, &particle->side);
    AddScaled(&particle->position, &particle->heading, 0.15f);
}
