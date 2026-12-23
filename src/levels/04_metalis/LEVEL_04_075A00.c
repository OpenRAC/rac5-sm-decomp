/* RAC5 role
 * Symbol: func_075A00
 * Name: FollowParticleSource
 * Kind: descriptive
 * Subsystem: Particles / Callbacks
 * Confidence: high
 * Behavior: Update callback of a particle that is bound to a moving source.
 *   It copies the present source position to the first point of the particle
 *   and puts the second point at the source position plus a fixed offset. A
 *   null particle is ignored.
 * Evidence: No direct call exists: LEVEL_04:0x075198 creates the particle
 *   and stores this function in its first word, together with the source
 *   position at 0x38. That the vector at 0x44 is the offset of the second
 *   point is inferred from its use here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x075A00; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x075A00 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    void *owner;
    void *def;
    const Vec3 *position;
    int zero;
    void *source;
    Vec3 offset;
} Link;

typedef struct {
    void (*update)(void);
    char pad04[8];
    Vec3 position;
    float size;
    int color;
    Vec3 target;
    float targetSize;
    Link link;
} Fx;

static __inline__ void Copy(Vec3 *r, const Vec3 *v)
{
    r->x = v->x;
    r->y = v->y;
    r->z = v->z;
}

static __inline__ void Add(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

void func_075A00(Fx *fx)
{
    if (fx != 0) {
        Link *link = &fx->link;

        Copy(&fx->position, link->position);
        Add(&fx->target, link->position, &link->offset);
    }
}
