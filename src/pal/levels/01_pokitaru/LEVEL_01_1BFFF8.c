/* RAC5 role
 * Symbol: func_1BFFF8
 * Name: TorsoAShot::update
 * Kind: descriptive
 * Subsystem: Weapons / Projectiles
 * Confidence: high
 * Behavior: Does nothing until the active flag is set. It then ages the shot
 *   and removes it after 5 seconds. Otherwise it moves the shot along its
 *   forward vector by speed times the time step, adds the same step to its two
 *   beams and five spark pieces, and tests the travelled segment. On a hit it
 *   removes the shot, after emitting five particles in random directions
 *   unless the result is 4.
 * Evidence: The class table names this slot TorsoAShot::update. func_1C04B0
 *   receives the previous position and returns the hit result, func_07C670
 *   removes the object and func_0DC240 emits one particle. The meaning of the
 *   result codes is unknown beyond these branches.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1C14A8
 */

/* LEVEL_01.REL:0x1C14A8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Beam {
    char pad00[0xC];
    Vec3 start;
    char pad18[8];
    Vec3 end;
} Beam;

typedef struct Setup {
    char pad00[0x10];
    float distance;
    float speed;
} Setup;

typedef struct Pieces {
    Beam *beams[2];
    Beam *sparks[5];
} Pieces;

typedef struct Shot {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    char pad40[0x14];
    Setup *setup;
    Pieces *pieces;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float age;
} Shot;

extern void func_07C670(Shot *o, int mode);
extern int func_1C04B0(Shot *o, Vec4 *from);
extern void func_0DC240(int group, Vec4 *pos, Vec4 *direction, float speed, float length, float width, unsigned int color, unsigned int fade, float thin, float life, int mode, float scale, int style, int context);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void RandUnit(Vec4 *d)
{
    float ang;
    float c;
    float s;
    float k;

    d->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    ang = (float)rand() * 2.925836239953128e-09f - 3.1415927f;
    c = cosf(ang);
    s = Sqrt(1.0f - c * c);
    if (ang < 0.0f)
        s = -s;
    k = Sqrt(1.0f - d->z * d->z);
    d->x = c * k;
    d->y = s * k;
}

static __inline__ void Copy3(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void Copy4(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static __inline__ void Scale(Vec4 *out, Vec4 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Move(Vec3 *p, Vec4 *step)
{
    p->x += step->x;
    p->y += step->y;
    p->z += step->z;
}

void func_1BFFF8(Shot *o, float dt)
{
    Setup *setup = o->setup;
    Pieces *pieces = o->pieces;
    Vec4 from;
    Vec4 step;
    unsigned int i;
    unsigned char j;
    int hit;

    if (o->flags & 1) {
        o->age += dt;
        if (o->age >= 5.0f) {
            func_07C670(o, 1);
            return;
        }
        Copy3(&from, &o->pos);
        Scale(&step, &o->forward, setup->speed * dt);
        Move((Vec3 *)&o->pos, &step);
        setup->distance += setup->speed * dt;
        Move(&pieces->beams[0]->start, &step);
        Move(&pieces->beams[0]->end, &step);
        Move(&pieces->beams[1]->start, &step);
        Move(&pieces->beams[1]->end, &step);
        for (i = 0; i < 5; i++)
            Move(&pieces->sparks[i]->start, &step);
        hit = func_1C04B0(o, &from);
        if (hit != -1) {
            if (hit != 4) {
                for (j = 0; j < 5; j++) {
                    Vec4 at;
                    Vec4 direction;

                    Copy4(&at, &o->pos);
                    RandUnit(&direction);
                    func_0DC240(0, &at, &direction, (0.10000001f * STEP), 0.5f, 0.03f, 0xFFFF0000, 0xFFFFFF, (0.001f * STEP * STEP), 1.0f, 0, 1.0f, 3, 0);
                }
            }
            func_07C670(o, 1);
        }
    }
}
