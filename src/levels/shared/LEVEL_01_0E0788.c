/* RAC5 role
 * Symbol: func_0E0788
 * Name: UpdateSpinningParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Steps the particles of every emitter in a ring. A particle whose
 *   life is below zero is dropped: the first one by moving the start of the
 *   live range, any other by copying the last particle over it. A live
 *   particle loses its life step, has its horizontal velocity scaled by its
 *   damping factor, is moved by its velocity and has its angle vector turned
 *   by its spin vector. The start index and the count of the emitter are
 *   stored again.
 * Evidence: The registration at LEVEL_01:0x0E31C8 passes this address as a
 *   callback for records of 0x54 bytes, the particle size used here. The ring,
 *   the particle array and the two half-word range fields match other accepted
 *   particle updates. The unread fields of the particle are not described.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E0788, LEVEL_02.REL + 0x0E7118,
 *   LEVEL_03.REL + 0x0E0570 and 14 more placements of this source; 17 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0E0788 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float life;
    float step;
    Vec3 pos;
    Vec3 velocity;
    char pad_20[0xC];
    Vec2 angle;
    Vec2 spin;
    float damping;
    char pad_40[0x14];
} Particle;

typedef struct Emitter {
    struct Emitter *prev;
    struct Emitter *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Emitter;

static __inline__ void ScaleFlat(Vec3 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

static __inline__ void AddTo(Vec3 *v, const Vec3 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

static __inline__ void Step(Particle *p)
{
    float x;
    float y;
    float s;
    float c;

    p->life -= p->step;
    ScaleFlat(&p->velocity, p->damping);
    AddTo(&p->pos, &p->velocity);
    x = p->angle.x;
    y = p->angle.y;
    s = p->spin.y;
    c = p->spin.x;
    p->angle.x = c * x - s * y;
    p->angle.y = c * y + s * x;
}

void func_0E0788(Emitter *head)
{
    Emitter *e;

    for (e = head->next; e != head; e = e->next) {
        Particle *first = e->particles + e->first;
        Particle *end = first + e->count;
        Particle *p = first;

        do {
            if (p->life < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    end--;
                    *p = *end;
                }
            } else {
                Step(p);
                p++;
            }
        } while (p != end);
        e->count = end - first;
        e->first = first - e->particles;
    }
}
