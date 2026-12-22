/* RAC5 role
 * Symbol: func_182680
 * Name: SpawnFallingMarker
 * Kind: descriptive
 * Subsystem: Effects / Falling marker
 * Confidence: medium
 * Behavior: Creates an object with func_1847F8, calls func_182E40 on each of
 *   the 150 particle entries of its slot, and places it at a fixed local
 *   offset transformed by the owner's matrix. It then computes the fall time
 *   to a fixed height and stores the horizontal velocity that covers the
 *   distance to the position in D_00220E40 in that time, together with the
 *   time itself. It returns the new object.
 * Evidence: The time is the square root of twice the height difference
 *   divided by the constant in D_00210F50, and both horizontal components are
 *   the position difference divided by the negated time. The slot byte selects
 *   a 0x2A30-byte block of D_00383788. The purpose of the field cleared at the
 *   end is still unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x182680; one complete USA placement
 */

/* LEVEL_05.REL:0x182680 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    char pad0[0x48];
} Particle;

typedef struct {
    V3 p;
    V3 v;
    float t;
    char blend[0x28];
    int block[5];
    unsigned char slot;
} State;

typedef struct {
    char pad0[0x58];
    State *state;
    char pad5C[0x70 - 0x5C];
    int i70;
} Obj;

typedef struct {
    char pad0[0x30];
    V3 pos;
} Hero;

extern const float D_00210F50[2];
extern const float D_00210F60[3];
extern Hero D_00220E40[1];
extern Particle D_00383788[][150];

extern Obj *func_1847F8(void *owner, void *target);
extern void func_182E40(Particle *particle);
extern void func_11E898(int *object);
extern float sqrtf(float x);

static __inline__ void CopyV3(V3 *d, const V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

Obj *func_182680(float *frame, void *target)
{
    Obj *o;
    State *s;
    Hero *hero;
    Particle *particle;
    Particle *end;
    V3 pos;
    V3 vel;
    const float *offset;
    float *up;
    float *side;
    float *origin;
    float k;
    float t;
    float from;

    o = func_1847F8(frame, target);
    s = o->state;
    particle = D_00383788[s->slot];
    end = particle + 150;
    do {
        func_182E40(particle);
        particle++;
    } while (particle < end);

    offset = D_00210F60;
    up = frame + 4;
    side = frame + 8;
    origin = frame + 12;
    k = offset[0];
    s->p.x = origin[0] + frame[0] * k;
    s->p.y = origin[1] + frame[1] * k;
    s->p.z = origin[2] + frame[2] * k;
    k = offset[1];
    s->p.x += up[0] * k;
    s->p.y += up[1] * k;
    s->p.z += up[2] * k;
    k = offset[2];
    s->p.x += side[0] * k;
    s->p.y += side[1] * k;
    s->p.z += side[2] * k;
    func_11E898(s->block);

    hero = D_00220E40;
    CopyV3(&pos, &hero->pos);
    t = sqrtf((53.7519989f - (s->p.y + s->p.y)) / D_00210F50[1]);
    vel.y = 0.0f;
    from = s->p.x;
    vel.x = (from - pos.x) / -t;
    from = s->p.z;
    vel.z = (from - pos.z) / -t;
    CopyV3(&s->v, &vel);
    s->t = t;
    o->i70 = 0;
    return o;
}
