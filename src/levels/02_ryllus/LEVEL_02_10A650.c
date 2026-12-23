/* RAC5 role
 * Symbol: func_10A650
 * Name: UpdateSplashParticle
 * Kind: descriptive
 * Subsystem: Particles / Splash
 * Confidence: high
 * Behavior: Update callback of a particle. It runs the common particle step
 *   and, when that step reports a landing, adds one oriented effect record at
 *   the position of the particle with a fixed color, two fixed direction
 *   vectors, a width of 0.08 and a life that ends at 1.5.
 * Evidence: An accepted effect function stores this address as the update
 *   function of the particles it creates. func_10A4B0 returns 1 when the
 *   particle has reached its floor height, and func_0F1888 adds an oriented
 *   record. Which effect it is on screen is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x10A650; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x10A650 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle {
    char pad00[0xC];
    Vec3 position;
} Particle;

extern Vec3 D_0022CE08;
extern Vec3 D_0022CE18;
extern int func_10A4B0(Particle *particle);
extern void func_0F1888(int kind, Vec3 *a, Vec3 *b, float width, unsigned int color, float end, float start, float angle,
                        int texture, Vec3 *c, int x, int flag);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_10A650(Particle *particle)
{
    Vec3 point;

    if (func_10A4B0(particle)) {
        Copy(&point, &particle->position);
        point.y += 0.0f;
        func_0F1888(2, &point, &D_0022CE08, 0.08f, 0xC04080FF, 1.5f, 0.9f, 0.0f, 0, &D_0022CE18, 3, 1);
    }
}
