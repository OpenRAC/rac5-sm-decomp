/* RAC5 role
 * Symbol: func_0FD560
 * Name: UpdateSplashParticle
 * Kind: descriptive
 * Subsystem: Particles / Splash
 * Confidence: high
 * Behavior: Update callback of a particle. It runs the common particle step
 *   and, when that step reports a landing, adds one oriented effect record at
 *   the position of the particle with a fixed color, two fixed direction
 *   vectors, a width of 0.08 and a life that ends at 1.5.
 * Evidence: An accepted effect function stores this address as the update
 *   function of the particles it creates. func_0FD3C0 returns 1 when the
 *   particle has reached its floor height, and func_0E4798 adds an oriented
 *   record. Which effect it is on screen is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0FD560; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0FD560 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle {
    char pad00[0xC];
    Vec3 position;
} Particle;

extern Vec3 D_00206D08;
extern Vec3 D_00206D18;
extern int func_0FD3C0(Particle *particle);
extern void func_0E4798(int kind, Vec3 *a, Vec3 *b, float width, unsigned int color, float end, float start, float angle,
                        int texture, Vec3 *c, int x, int flag);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_0FD560(Particle *particle)
{
    Vec3 point;

    if (func_0FD3C0(particle)) {
        Copy(&point, &particle->position);
        point.y += 0.0f;
        func_0E4798(2, &point, &D_00206D08, 0.08f, 0xC04080FF, 1.5f, 0.9f, 0.0f, 0, &D_00206D18, 3, 1);
    }
}
