/* RAC5 role
 * Symbol: func_12C2D8
 * Name: UpdateApproachTarget
 * Kind: descriptive
 * Subsystem: Actors / Enemy behaviour
 * Confidence: medium
 * Behavior: Clears a target that is missing or has one of the flag bits
 *   0x40E and asks for the next idle mode. Otherwise it computes the distance
 *   and direction to the target. In the modes 0, 1, 5 and 6 it switches to the
 *   attack mode of the current descriptor when the target is within its range
 *   and far enough ahead of the actor. In all other cases it moves towards the
 *   target with one steering set from four units on, and nearer with a copy
 *   whose speed shrinks with the distance.
 * Evidence: func_12ED48 returns the 12-byte attack descriptor with range,
 *   cosine and mode, and func_12BCF8 is the mode change used by the
 *   neighbouring functions. func_12D2C8 receives the target position and the
 *   steering set. The meaning of the other steering values is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x12C2D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x12C2D8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Target {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x28];
    unsigned int flags;
} Target;

typedef struct Brain {
    char pad00[0x5C];
    int mode;
    char pad60[0xC];
    Target *target;
} Brain;

typedef struct Actor {
    char pad00[0x20];
    Vec3 dir;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x1C];
    Brain *brain;
} Actor;

typedef struct Attack {
    float range;
    float facing;
    unsigned char mode;
} Attack;

typedef struct Steer {
    float w00[6];
    float speed;
    float w1C[9];
} Steer;

extern Steer D_001EE488;
extern Steer D_001EE4C8;

extern float sqrtf(float x);
extern int func_12BAF0(Actor *a);
extern void func_12BCF8(Actor *a, int mode, int c);
extern Attack *func_12ED48(Actor *a, Brain *b);
extern int func_12D2C8(Actor *a, Vec3 *pos, Steer *steer);

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ int InAttackMode(Brain *b)
{
    return b->mode == 0 || b->mode == 1 || b->mode == 5 || b->mode == 6;
}

void func_12C2D8(Actor *a)
{
    Brain *b;
    Target *t;
    Vec3 *pos;
    Attack *attack;
    Vec3 dir;
    Steer steer;
    float len;
    float rt;
    float inv;
    float len2;
    Vec3 *fwd;

    b = a->brain;
    if (b->target == 0 || (b->target->flags & 0x40E)) {
        b->target = 0;
        func_12BCF8(a, func_12BAF0(a) & 0xFF, 0);
        return;
    }
    t = b->target;
    pos = &t->pos;
    fwd = &a->dir;
    Sub(&dir, pos, &a->pos);
    len2 = Dot(&dir, &dir);
    if (len2 < 2.3841858e-07f) {
        dir.x = a->dir.x;
        dir.y = fwd->y;
        dir.z = fwd->z;
        len = 0.0f;
    } else {
        rt = sqrtf(len2);
        inv = 1.0f / rt;
        len = rt;
        dir.x = inv * dir.x;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    attack = func_12ED48(a, b);
    if ((unsigned char)InAttackMode(b) && len <= attack->range && attack->facing <= Dot(&dir, &a->dir)) {
        func_12BCF8(a, attack->mode, 0);
        return;
    }
    if (4.0f <= len) {
        func_12D2C8(a, pos, &D_001EE4C8);
    } else {
        steer = D_001EE488;
        steer.speed = steer.speed * len * 0.25f;
        func_12D2C8(a, pos, &steer);
    }
}
