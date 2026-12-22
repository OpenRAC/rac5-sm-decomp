/* RAC5 role
 * Symbol: func_15EA78
 * Name: SetPatrolState
 * Kind: descriptive
 * Subsystem: Actors / Patrol
 * Confidence: high
 * Behavior: Stores a new state in an actor and performs its entry work.
 *   State 1 advances the waypoint index and wraps it to 0 at the end of the
 *   path. State 2 stops the actor and state 3 sets its speed to 2, and both
 *   store the unit direction from the actor to the current waypoint.
 * Evidence: The index is compared with the path's own count, and the
 *   direction is the normalized difference between the waypoint and the actor
 *   position. The names of the states and the meaning of the cleared mode byte
 *   are still unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15EA78; one complete USA placement
 */

/* LEVEL_19.REL:0x15EA78 */
typedef struct { float x, y, z, w; } P4;
typedef struct { float x, y, z; } V3;
typedef struct {
    char pad0[4];
    P4 *tbl;
    char pad8[0x14 - 8];
    unsigned short limit;
} Path;
typedef struct {
    Path *path;
} Link;
typedef struct {
    char pad0[0x348];
    V3 dir;
    char pad354[0x389 - 0x354];
    unsigned char idx;
} Brain;
typedef struct {
    char pad0[0x30];
    V3 pos;
    char pad3C[0x45 - 0x3C];
    unsigned char state;
    unsigned char mode;
    char pad47[0x54 - 0x47];
    Link *link;
    Brain *brain;
    char pad5C[0x70 - 0x5C];
    float speed;
} Obj;
extern float sqrtf(float x);

static inline P4 *PathPoint(Path *path, int i)
{
    return (P4 *)(i * sizeof(P4) + (int)path->tbl);
}

static inline void Sub3(V3 *o, V3 *a, V3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void Normalize3(V3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.3841858e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static inline void aim(Obj *o)
{
    Brain *b = o->brain;

    Sub3(&b->dir, (V3 *)PathPoint(o->link->path, b->idx), &o->pos);
    Normalize3(&b->dir);
}

void func_15EA78(Obj *o, unsigned char state)
{
    Link *l;
    Brain *b;

    l = o->link;
    b = o->brain;
    switch (state) {
    case 1:
        o->mode = 0;
        b->idx++;
        if (!(b->idx < l->path->limit))
            b->idx = 0;
        break;
    case 2:
        o->mode = 0;
        o->speed = 0.0f;
        aim(o);
        break;
    case 3:
        o->speed = 2.0f;
        aim(o);
        break;
    }
    o->state = state;
}
