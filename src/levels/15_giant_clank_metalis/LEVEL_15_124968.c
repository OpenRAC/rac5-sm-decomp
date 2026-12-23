/* RAC5 role
 * Symbol: func_124968
 * Name: EmitExhaustTrail
 * Kind: descriptive
 * Subsystem: Particles / Engine exhaust
 * Confidence: high
 * Behavior: Emits a given number of exhaust particles spread over the path
 *   that a nozzle made between the last and the current frame. The start and
 *   end points are the two nozzle positions moved along their directions by
 *   the offset from the settings. Position and direction are interpolated from
 *   the first time fraction in equal steps. Every particle gets a velocity of
 *   the set speed against the direction, a position moved back by that
 *   velocity, its settings and its remaining life, which falls with every
 *   step. The run stops when the pool has no free particles.
 * Evidence: The caller LEVEL_15:0x1353E8 fills the emitter with the current
 *   and previous position and direction of 14 nozzles and passes the particle
 *   count, first fraction and step. func_07B5A8 reserves particles and returns
 *   how many it could give. The particle fields match those written by the
 *   neighbour LEVEL_15:0x123FA0.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x124968, LEVEL_21.REL + 0x124968; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x124968 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x10];
    float speed;
    char pad14[8];
    float offset;
    float rate;
} Config;

typedef struct {
    Vec3 position;
    Vec3 previous;
    Vec3 direction;
    Vec3 previous_direction;
    const Config *config;
} Emitter;

typedef struct {
    float life;
    Vec3 position;
    Vec3 velocity;
    const Config *config;
} Particle;

extern float sqrtf(float x);
extern Particle *func_07B5A8(int *emitted, int *pool, int count);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, float amount, const Vec3 *v)
{
    out->x = amount * v->x;
    out->y = amount * v->y;
    out->z = amount * v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float amount)
{
    out->x = a->x + b->x * amount;
    out->y = a->y + b->y * amount;
    out->z = a->z + b->z * amount;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ unsigned char SetLength(Vec3 *out, const Vec3 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (squared < 2.384185791015625e-07f) {
        return 0;
    }
    scale = length / Sqrt(squared);
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

void func_124968(int *pool, const Emitter *emitter, int count, float first, float step)
{
    const Config *config = emitter->config;
    float speed = config->speed;
    float offset = config->offset;
    float rate = config->rate;
    float life = 1.0f - first * rate;
    float life_step = step * rate;
    Vec3 start;
    Vec3 end;
    Vec3 move;
    Vec3 turn;
    Vec3 move_step;
    Vec3 turn_step;
    Vec3 position;
    Vec3 direction;

    AddScaled(&start, &emitter->position, &emitter->direction, offset);
    AddScaled(&end, &emitter->previous, &emitter->previous_direction, offset);
    Subtract(&move, &end, &start);
    Subtract(&turn, &emitter->previous_direction, &emitter->direction);
    Scale(&move_step, step, &move);
    Scale(&turn_step, step, &turn);
    AddScaled(&position, &start, &move, first);
    AddScaled(&direction, &emitter->direction, &turn, first);
    while (count > 0) {
        int emitted;
        Particle *block = func_07B5A8(&emitted, pool, count);
        Particle *particle;
        Particle *last;

        if (emitted == 0) {
            break;
        }
        particle = block;
        last = particle + emitted;
        do {
            if (!SetLength(&particle->velocity, &direction, -speed)) {
                Scale(&particle->velocity, -speed, &emitter->previous_direction);
            }
            Subtract(&particle->position, &position, &particle->velocity);
            particle->life = life;
            particle->config = config;
            life -= life_step;
            Add(&position, &position, &move_step);
            Add(&direction, &direction, &turn_step);
            particle++;
        } while (particle != last);
        count -= emitted;
    }
}
