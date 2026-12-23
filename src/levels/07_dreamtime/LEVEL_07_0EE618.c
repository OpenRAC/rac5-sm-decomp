/* RAC5 role
 * Symbol: func_0EE618
 * Name: Ribbon_ExtendToPoint
 * Kind: descriptive
 * Subsystem: Particles / Ribbon
 * Confidence: high
 * Behavior: Extends a ribbon to a new point. When a break is asked for, and
 *   also when the ribbon has fewer than two particles or the point is at least
 *   the given square distance away from the second last particle, it adds a
 *   particle for the point; a break first adds two particles of zero width,
 *   one at the old end and one at the new point. Otherwise it moves the last
 *   particle to the point. Every written particle gets age 1, the position,
 *   the direction, the width and an end time.
 * Evidence: func_099640 is the named library function
 *   PAR_Emit__FPiP9PAR_Groupi. Particles are 0x24 bytes in blocks with a start
 *   and a count, and the life time comes from +0x14 of the group settings. The
 *   body repeats the accepted LEVEL_01:0ED3D8; why the module holds a second
 *   copy is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0EE618; 37 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0EE618 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle {
    float age;
    Vec3 pos;
    Vec3 dir;
    float width;
    float expiry;
} Particle;

typedef struct Block {
    struct Block *next;
    struct Block *prev;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Block;

typedef struct Settings {
    char pad_00[0x14];
    float life;
} Settings;

typedef struct Group {
    Block *first;
    Block *last;
    char pad_08[0xC];
    Settings *settings;
} Group;

typedef struct Point {
    Vec3 pos;
    Vec3 dir;
    float width;
    float time;
} Point;

extern Vec3 D_0022CB78;

extern Particle *func_099640(int *count, Group *group, int request);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float DistSq3(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ Particle *Last(Group *group)
{
    Block *block = group->first;
    int i = block->start + block->count - 1;

    return &block->particles[i];
}

static __inline__ void *FromEnd(Group *group, int index, int size)
{
    Block *block;

    for (block = group->first; block != (Block *)group; block = block->next) {
        int need = index + 1;
        int i = block->count - need;

        if (i >= 0) {
            return (char *)block->particles + (block->start + i) * size;
        }
        index -= block->count;
    }
    return 0;
}

static __inline__ void Write(Particle *p, const Point *point, const Settings *settings)
{
    p->age = 1.0f;
    Copy3(&p->pos, &point->pos);
    Copy3(&p->dir, &point->dir);
    p->width = point->width;
    p->expiry = point->time + settings->life;
}

static __inline__ void EmitJoint(Group *group, const Point *point, int split)
{
    int n0;
    int n1;
    int n2;
    Particle *p0;
    Particle *p1;
    Particle *p2;

    if (split != 0 && group->last != (Block *)group) {
        Particle *last = Last(group);
        float age = last->age;
        Vec3 pos = last->pos;

        p0 = func_099640(&n0, group, 1);
        if (n0 == 0) {
            return;
        }
        p0->age = age;
        Copy3(&p0->pos, &pos);
        Copy3(&p0->dir, &D_0022CB78);
        p0->width = 0.0f;
        p0->expiry = 0.0f;
        p1 = func_099640(&n1, group, 1);
        if (n1 == 0) {
            return;
        }
        p1->age = 1.0f;
        Copy3(&p1->pos, &point->pos);
        Copy3(&p1->dir, &D_0022CB78);
        p1->width = 0.0f;
        p1->expiry = 0.0f;
    }
    p2 = func_099640(&n2, group, 1);
    if (n2 != 0) {
        Write(p2, point, group->settings);
    }
}

void func_0EE618(Group *group, const Point *point, int split, float minDist)
{
    if (split) {
        EmitJoint(group, point, split);
    } else {
        Particle *p = FromEnd(group, 1, sizeof(Particle));

        if (p == 0 || DistSq3(&point->pos, &p->pos) >= minDist) {
            EmitJoint(group, point, split);
        } else {
            Write(Last(group), point, group->settings);
        }
    }
}
