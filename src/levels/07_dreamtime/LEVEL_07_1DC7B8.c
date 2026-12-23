/* RAC5 role
 * Symbol: func_1DC7B8
 * Name: FollowAnchorOrRelease
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Counts a particle's timer down and keeps the particle at an
 *   offset from its anchor, with its end point a fixed length away, while its
 *   level changes by a constant step. When the timer runs out or the owner has
 *   one of the flags 2 or 4, the particle is released.
 * Evidence: The release clears D_0020A698 when it holds this particle and
 *   calls func_099820 otherwise. The start is the sum of the stored offset and
 *   the anchor position on every call. Which weapon or object owns the effect
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1DC7B8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1DC7B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x64];
    int flags;
} Owner;

typedef struct {
    int timer;
    Vec3 length;
    const Vec3 *anchor;
    Vec3 offset;
    Owner *owner;
    unsigned char fade;
} Attachment;

typedef struct {
    char pad_00[6];
    unsigned char level;
    char pad_07[5];
    Vec3 start;
    char pad_18[8];
    Vec3 end;
    char pad_2C[4];
    Attachment attachment;
} Particle;

struct ActiveParticle {
    Particle *record;
};

extern struct ActiveParticle D_0020A698;
extern void func_099820(Particle *particle);

static __inline__ void Release(Particle *particle)
{
    if (particle != 0) {
        if (particle == D_0020A698.record)
            D_0020A698.record = 0;
        else
            func_099820(particle);
    }
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void func_1DC7B8(Particle *particle)
{
    Attachment *attachment = &particle->attachment;

    if (--attachment->timer < 0 || (attachment->owner->flags & 6) != 0) {
        Release(particle);
    } else {
        Add(&particle->start, &attachment->offset, attachment->anchor);
        Add(&particle->end, &particle->start, &attachment->length);
        particle->level += attachment->fade;
    }
}
