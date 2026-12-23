/* RAC5 role
 * Symbol: func_125EF0
 * Name: UpdateCurvedShot
 * Kind: descriptive
 * Subsystem: Particles / Curved shot
 * Confidence: medium
 * Behavior: Updates all particles of a group. Each particle loses the time
 *   step of the group; expired ones are counted and dropped from the front of
 *   their block. The others get a new position from three weighted points, the
 *   origin of the group, a bend point and the target, and their two-component
 *   direction is turned by a fixed angle. Between the old and the new position
 *   four trail records with falling opacity are written. Free trail records
 *   are fetched and committed in batches, and a block is emptied when none are
 *   left. Returns nothing.
 * Evidence: func_07B678 tells where the next trail records go and how many
 *   are free, func_07B5A8 is the accepted emit call that commits them.
 *   LEVEL_15:126950 registers this body with records of 56 bytes together with
 *   the setup callback. Which weapon or enemy uses the group is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x125EF0, LEVEL_21.REL + 0x125EF0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x125EF0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Particle {
    float life;
    Vec3 pos;
    Vec3 target;
    Vec3 bend;
    float dirX;
    float dirY;
    float cosine;
    float sine;
} Particle;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Block;

typedef struct Timing {
    char pad_00[0x20];
    float step;
} Timing;

typedef struct Settings {
    char pad_00[0xC];
    float fade;
} Settings;

typedef struct Trail {
    float alpha;
    Vec3 pos;
    Settings *settings;
} Trail;

typedef struct Group {
    Block *last;
    Block *first;
    char pad_08[0xC];
    Timing *timing;
    int trail;
    Settings *settings;
    Vec3 origin;
    int expired;
} Group;

extern void *func_07B5A8(int *count, int index, int extra);
extern Trail *func_07B678(int *count, int index);

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Commit(Group *group, int count)
{
    int emitted;

    if (count != 0)
        func_07B5A8(&emitted, group->trail, count);
}

static __inline__ void Turn(Particle *p)
{
    float x = p->dirX;
    float y = p->dirY;
    float s = p->sine;
    float c = p->cosine;

    p->dirX = c * x - s * y;
    p->dirY = c * y + s * x;
}

void func_125EF0(Group *group)
{
    Trail *base = 0;
    Trail *out = 0;
    Trail *end = 0;
    Settings *settings = group->settings;
    float step = group->timing->step;
    float fade = settings->fade * 0.25f;
    const Vec3 *origin = &group->origin;
    Block *block;

    for (block = group->first; block != (Block *)group; block = block->next) {
        Particle *first = &block->particles[block->start];
        Particle *last = first + block->count;
        Particle *p = first;

        do {
            float life = p->life - step;
            float t, s, a, b, c;
            float x, y, z;
            float dx, dy, dz;
            float tx, ty, tz;
            float alpha;
            int i;

            if (life < 0.0f) {
                first++;
                p++;
                group->expired++;
                continue;
            }
            t = life * life;
            s = 1.0f - t;
            a = t * t;
            b = t * s;
            c = s * s;
            p->life = life;
            Turn(p);

            x = p->target.x * a + p->bend.x * b + origin->x * c;
            y = p->target.y * a + p->bend.y * b + origin->y * c;
            z = p->target.z * a + p->bend.z * b + origin->z * c;
            dx = (x - p->pos.x) * 0.25f;
            dy = (y - p->pos.y) * 0.25f;
            dz = (z - p->pos.z) * 0.25f;
            tx = x;
            ty = y;
            tz = z;
            i = 4;
            alpha = 1.0f;
            do {
                if (out == end) {
                    int free;

                    Commit(group, out - base);
                    base = func_07B678(&free, group->trail);
                    if (free == 0) {
                        first = last;
                        break;
                    }
                    out = base;
                    end = base + free;
                }
                tx -= dx;
                ty -= dy;
                tz -= dz;
                Set(&out->pos, tx, ty, tz);
                out->alpha = alpha;
                alpha -= fade;
                out->settings = settings;
                out++;
            } while (--i != 0);
            Set(&p->pos, x, y, z);
            p++;
        } while (p != last);
        block->count = last - first;
        block->start = first - block->particles;
    }
    Commit(group, out - base);
}
