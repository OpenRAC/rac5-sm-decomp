/* RAC5 role
 * Symbol: func_203858
 * Name: UpdateBouncingDebris
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Walks the emitter's particle blocks. Each particle with a
 *   noticeable spin angle has its rotation multiplied by a rotation about its
 *   axis. Gravity is subtracted from its vertical velocity and the velocity
 *   added to its position. While it has bounces left and goes below the upper
 *   plane it is put on the plane, its velocity is damped and reversed, its
 *   spin is scaled by a random factor from 0.5 to 1.5 with a 30 percent chance
 *   of a sign change, and one bounce is used. With no bounces left, a particle
 *   below the lower plane is replaced by the last one and the count shrinks.
 * Evidence: The rotation and matrix product come from func_135320 and
 *   func_136C80 and the random scale is 1 / 2^31. The two planes are the
 *   emitter's height plus and minus its radius field; the object type is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x203858; one complete USA placement
 */

/* LEVEL_08.REL:0x203858 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float rotation[3][4];
    Vec3 position;
    float pad_3C;
    Vec3 velocity;
    int bounces;
    Vec3 axis;
    float spin;
} Particle;

typedef struct Block {
    struct Block *next;
    char pad_04[8];
    Particle *particles;
    int count;
} Block;

typedef struct {
    float gravity;
    float bounce;
    float friction;
} Config;

typedef struct {
    char pad_00[8];
    Block *blocks;
    char pad_0C[0xD8];
    float radius;
    float floor;
    Config *config;
} Emitter;

extern int rand(void);
extern void func_135320(float *rotation, float *axis, float angle);
extern void func_136C80(float *out, float *a, float *b);

static __inline__ void Accumulate3(Vec3 *r, Vec3 *a)
{
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

static __inline__ float Random(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    return low + Random() * (high - low);
}

void func_203858(Emitter *e)
{
    Block *block;
    Particle *p;
    float high;
    float gravity;
    float bounce;
    Particle *end;
    float turn[12];
    float low;
    float friction;

    high = e->floor + e->radius;
    low = e->floor - e->radius;
    bounce = -e->config->bounce;
    gravity = e->config->gravity;
    friction = e->config->friction;
    for (block = e->blocks; block; block = block->next) {
        p = block->particles;
        end = p + block->count;
        do {
            if (__builtin_fabsf(p->spin) > 0.0001f) {
                func_135320(turn, &p->axis.x, p->spin);
                func_136C80(p->rotation[0], p->rotation[0], turn);
            }
            p->velocity.y -= gravity;
            Accumulate3(&p->position, &p->velocity);
            if (p->bounces) {
                if (p->position.y < high) {
                    p->position.y = high;
                    p->velocity.x *= friction;
                    p->velocity.z *= friction;
                    p->velocity.y *= bounce;
                    p->spin *= RandomRange(0.5f, 1.5f);
                    if (Random() < 0.3f)
                        p->spin = -p->spin;
                    p->bounces--;
                }
                p++;
            } else if (p->position.y < low) {
                end--;
                *p = *end;
            } else {
                p++;
            }
        } while (p != end);
        block->count = end - block->particles;
    }
}
