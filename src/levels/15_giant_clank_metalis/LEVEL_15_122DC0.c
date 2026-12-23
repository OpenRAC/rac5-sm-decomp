/* RAC5 role
 * Symbol: func_122DC0
 * Name: EmitShotParticle
 * Kind: descriptive
 * Subsystem: Giant Clank / Particles
 * Confidence: high
 * Behavior: Emits one particle at a position. Its velocity is the direction
 *   scaled to the speed that covers the range of the parameter record in the
 *   life time, which gets a random factor. The particle keeps full life, the
 *   life rate, a ratio of the range and a pointer to the parameters. Does
 *   nothing when no particle is free.
 * Evidence: func_07B5A8 returns a new particle record and the number
 *   obtained, as in the other emitters of this module, and func_020E18 returns
 *   the random factor. LEVEL_15:0FDEA0 calls this body for the shot of several
 *   gun kinds. The use of the ratio at +0x20 by the drawing code is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x122DC0, LEVEL_21.REL + 0x122DC0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x122DC0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Emitter {
    float life;
    float f4;
    float inner;
    float outer;
} Emitter;

typedef struct Particle {
    float life;
    float rate;
    Vec3 pos;
    Vec3 vel;
    float ratio;
    Emitter *emitter;
} Particle;

extern void *func_07B5A8(int *count, int index, int extra);
extern float func_020E18(void);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale(Vec3 *d, float k, const Vec3 *s)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

void func_122DC0(int index, const Vec3 *pos, const Vec3 *dir, Emitter *emitter)
{
    int count;
    Particle *p = func_07B5A8(&count, index, 1);

    if (count != 0) {
        float time = emitter->life * func_020E18();
        float range = emitter->outer;
        float rate;
        float ratio;

        time = range / time;
        ratio = range / (range - emitter->inner);
        rate = 1.0f / time;
        Copy(&p->pos, pos);
        Scale(&p->vel, range * rate, dir);
        p->life = 1.0f;
        p->rate = rate;
        p->ratio = ratio;
        p->emitter = emitter;
    }
}
