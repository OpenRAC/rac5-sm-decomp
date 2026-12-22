/* RAC5 role
 * Symbol: func_156ED8
 * Name: UpdateConveyorBelt
 * Kind: descriptive
 * Subsystem: Conveyor belts / Hero push
 * Confidence: medium
 * Behavior: Does nothing when byte 0x331 of the hero is clear or when the
 *   float at 0x340 is larger than 0.1 in size. Otherwise walks the faces of
 *   the belt and takes the hero position relative to the matching point; a
 *   face is skipped when the hero is above its plane, when the hero is below
 *   it and outside the radius (or for face 0), or when the projected point is
 *   more than 0.1 off in height or outside the radius. For the first face that
 *   remains, adds the face normal scaled to the belt speed to the hero push
 *   vector and stops.
 * Evidence: The class callback table names this body ConveyorBelt::update.
 *   D_0023E540 is the hero record, with the position at 0x30 and the
 *   accumulated push at 0xAA4. The meaning of hero fields 0x331 and 0x340 is
 *   not settled.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x156ED8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x156ED8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Player {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x331 - 0x3C];
    unsigned char active;
    char pad_332[0xE];
    float f340;
    char pad_344[0xAA4 - 0x344];
    Vec3 push;
} Player;

typedef struct Faces {
    Vec4 planes[32];
    unsigned int count;
} Faces;

typedef struct Points {
    char pad_00[4];
    Vec4 *v;
} Points;

typedef struct Belt {
    Points *points;
    float speed;
    float radiusSq;
} Belt;

typedef struct Obj {
    char pad_00[0x54];
    Belt *belt;
    Faces *faces;
} Obj;

extern Player D_0023E540;
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ int Still(Player *p)
{
    return fabsf(p->f340) <= 0.1f;
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *d, Vec3 *a)
{
    d->x = d->x + a->x;
    d->y = d->y + a->y;
    d->z = d->z + a->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void SetLength(Vec3 *d, Vec3 *a, float len)
{
    float k;

    k = len / sqrtf(Dot(a, a));
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ Vec3 *PointAt(Points *p, unsigned int i)
{
    return (Vec3 *)&p->v[i];
}

void func_156ED8(Obj *o)
{
    Belt *belt;
    Faces *faces;
    Points *points;
    Vec3 d;
    Vec3 q;
    Vec3 s;
    float dot;
    unsigned char still;
    unsigned int i;
    Vec4 *plane;
    Player *player;
    Vec3 *pos;

    belt = o->belt;
    faces = o->faces;
    player = &D_0023E540;
    if (player->active == 0)
        return;
    still = Still(player);
    if (still == 0)
        return;
    points = belt->points;
    pos = &player->pos;
    for (i = 0; i < faces->count; i++) {
        plane = &faces->planes[i];
        Sub(&d, pos, PointAt(points, i));
        dot = Dot(&d, (Vec3 *)plane);
        if (plane->w < dot)
            continue;
        if (dot < 0.0f && (i == 0 || belt->radiusSq < d.x * d.x + d.z * d.z))
            continue;
        AddScaled(&q, &d, (Vec3 *)plane, -dot);
        if (0.1f < fabsf(q.y))
            continue;
        if (q.x * q.x + q.z * q.z <= belt->radiusSq) {
            SetLength(&s, (Vec3 *)plane, belt->speed);
            Add(&player->push, &s);
            break;
        }
    }
}
