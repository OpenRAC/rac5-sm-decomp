/* LEVEL_05:0x0E27C0 -- placement copy of LEVEL_01_0E4D50.c: per-frame update of a drifting sprite effect: ages it, fades its alpha near the end, integrates position, velocity and spin, and releases it when it expires. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float vx, vy, vz;
    float life;
    float fadeAt;
    float spinA;
    float spinB;
    float f40;
    float grav;
    float drag;
    float f4C;
    float fadeRate;
    char pad30[3];
    char flag;
} Motion;

typedef struct {
    int w00;
    int w04;
    unsigned int color;
    Vec3 pos;
    float f18;
    float s1C;
    float s20;
    Motion m;
} Fx;

static __inline__ void Add3(Vec3 *d, Vec3 *s)
{
    d->x = d->x + s->x;
    d->y = d->y + s->y;
    d->z = d->z + s->z;
}

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001E5718;
extern void func_094EA0(Fx *e);
extern int func_1DA670(float v);

int func_0E27C0(Fx *e)
{
    Motion *m;
    float a;
    float d;
    float s;
    float cosv;
    float rx;
    float sinv;
    float ry;
    unsigned int c;

    m = &e->m;
    e->f18 = e->f18 + m->f40;
    m->life = m->life - 1.0f;
    if (m->life <= 0.0f || (m->flag != 0 && e->f18 < 0.0f)) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            if (e != 0) {
                if (e == D_001E5718.record) {
                    D_001E5718.record = 0;
                } else {
                    func_094EA0(e);
                }
            }
            return 0;
        } while (0);
    }
    if (m->life < m->fadeAt) {
        a = (float)(e->color >> 24) - m->fadeRate;
        if (a < 0.0f) {
            a = 0.0f;
        }
        c = e->color;
        e->color = ((unsigned int)func_1DA670(a) << 24) | (c & 0xFFFFFF);
    }
    Add3(&e->pos, (Vec3 *)m);
    d = m->drag;
    s = m->vy - m->grav;
    m->vy = s;
    m->vx = m->vx * d;
    m->vz = m->vz * d;
    if (0.0f < s) {
        m->vy = s * d;
    }
    ry = e->s20;
    rx = e->s1C;
    sinv = m->spinA;
    cosv = m->spinB;
    e->s20 = cosv * ry - sinv * rx;
    e->s1C = cosv * rx + sinv * ry;
    return 1;
}

/* RAC5 role
 * Symbol: func_0E27C0
 * Name: SparkSprite_UpdateInternal
 * Kind: descriptive
 * Subsystem: Particles / Motion
 * Confidence: high
 * Behavior: Moves a spark sprite by one frame. It changes the size by a
 *   fixed step and takes 1 from the remaining life; when the life is over,
 *   or a marked sprite has shrunk below zero, the sprite is released and
 *   the result is 0. Otherwise the alpha falls by a fixed step once the
 *   life is below a limit, the velocity is added to the position, gravity
 *   lowers the vertical speed, and drag slows the horizontal speed and a
 *   rising vertical one. The rotation then advances by a stored sine and
 *   cosine, and the result is 1.
 * Evidence: The function of Secret Agent Clank with the retail symbol
 *   SparkSprite_UpdateInternal__FP8Particle has nearly the same code, and
 *   the function that creates these sprites, LEVEL_01:0x0E3820, is
 *   SparkSprite_SpawnEmu there. The update callback LEVEL_01:0x0E4F40 calls
 *   it and ignores the result. func_094EA0 is PAR_UnitDestroy, func_1DA670
 *   is fptoui, and D_001E5718 holds the particle that is being updated,
 *   which is cleared instead of released.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0E27C0; 20 complete USA placements
 *   share this behavior
 */
