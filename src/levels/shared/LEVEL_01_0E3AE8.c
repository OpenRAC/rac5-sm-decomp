/* RAC5 role
 * Symbol: func_0E3AE8
 * Name: UpdateSpinningParticles
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Advances every particle in a ring of chunks by one frame. A
 *   particle with a delay only counts the delay down. An expired one is
 *   removed: at the front of the chunk the start moves on, otherwise the last
 *   particle is copied over it. The others lose one frame of life, fade their
 *   alpha by a step near the end of their life, move by their velocity, get
 *   gravity and drag, where the vertical drag works only upward, and turn
 *   their sine and cosine pair by a fixed rotation. The first index and the
 *   count of each chunk are stored back.
 * Evidence: The function has no callees; its address is passed as the update
 *   routine when a particle group is registered. The chunks form a ring with
 *   the head at the argument and the records are 72 bytes. The effect that
 *   owns the group and the use of the phase value at 0x24 are not established
 *   here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E3AE8, LEVEL_02.REL + 0x0EA478,
 *   LEVEL_03.REL + 0x0E38D0 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0E3AE8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    char pad18[2];
    signed char fade_step;
    unsigned char delay;
    unsigned short life;
    unsigned short fade_life;
    unsigned int color;
    float phase;
    float sine;
    float cosine;
    float spin_sine;
    float spin_cosine;
    float phase_step;
    float gravity;
    float drag;
    int pad44;
} Particle;

typedef struct Chunk {
    int pad00;
    struct Chunk *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Chunk;

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_0E3AE8(Chunk *ring)
{
    Chunk *chunk;
    Particle *first;
    Particle *end;
    Particle *particle;

    for (chunk = ring->next; chunk != ring; chunk = chunk->next) {
        first = chunk->particles + chunk->first;
        end = first + chunk->count;
        particle = first;
        do {
            int delay = particle->delay;

            if (delay != 0) {
                particle->delay = delay - 1;
                particle++;
            } else {
                int life = particle->life - 1;

                if (life <= 0) {
                    if (particle == first) {
                        first++;
                        particle = first;
                    } else {
                        end--;
                        *particle = *end;
                    }
                } else {
                    float x;
                    float y;
                    float z;
                    float sine;
                    float cosine;

                    particle->life = life;
                    if (life < particle->fade_life) {
                        unsigned int color = particle->color;
                        int alpha = Max((int)(color >> 24) - particle->fade_step, 0);

                        color = (color & 0xFFFFFF) | (alpha << 24);
                        particle->color = color;
                    }
                    x = particle->velocity.x;
                    y = particle->velocity.y;
                    z = particle->velocity.z;
                    particle->position.x += x;
                    particle->position.y += y;
                    particle->position.z += z;
                    y -= particle->gravity;
                    x *= particle->drag;
                    z *= particle->drag;
                    if (y > 0.0f) {
                        y *= particle->drag;
                    }
                    Set(&particle->velocity, x, y, z);
                    particle->phase += particle->phase_step;
                    cosine = particle->cosine;
                    sine = particle->sine;
                    particle->cosine = particle->spin_cosine * cosine - particle->spin_sine * sine;
                    particle->sine = particle->spin_cosine * sine + particle->spin_sine * cosine;
                    particle++;
                }
            }
        } while (particle != end);
        chunk->count = end - first;
        chunk->first = first - chunk->particles;
    }
}
