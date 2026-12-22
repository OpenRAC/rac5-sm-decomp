/* RAC5 role
 * Symbol: func_1BFCB8
 * Name: ChooseSidestepTarget
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Sets a 90-frame timer, starts animation 11 when it is not
 *   playing and takes a side, left or right, from the last choice or at
 *   random. It tests the point one step to that side and then the point on the
 *   other side: a point is taken when func_031200 accepts it and func_1BFBB8
 *   finds the way from it clear. The chosen point becomes the move target and
 *   the side is remembered; when neither point is clear it falls back to the
 *   first one that func_031200 accepted, else to the second. Returns nothing.
 * Evidence: The points are the position plus or minus the side row of the
 *   matrix, func_01ACB0 returns the hero position used for the direction, and
 *   func_1BFBB8 is the line query that ignores the object itself. Byte 0x93 of
 *   the state keeps the side plus one.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BFCB8; one complete USA placement
 */

/* LEVEL_02.REL:0x1BFCB8 */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    Vec4 side;
    char pad10[0x20];
    Vec4 pos;
    char pad40[0x14];
    Vec2 *target;
    unsigned char *state;
} Object;

extern int func_083710(Object *o);
extern void func_0835F8(Object *o, unsigned int idx, float blend, int a, int b, float offset);
extern int rand(void);
extern int func_031200(Vec2 *target, Vec4 *pos, int flag);
extern Vec3 *func_01ACB0(void);
extern int func_1BFBB8(Object *o, Vec4 *pos, Vec2 *dir, float dist);

static __inline__ float SetLength(Vec2 *v, float size)
{
    float scale;
    float len;

    scale = v->x * v->x + v->z * v->z;
    if (scale < 2.3841858e-07f) {
        return 0.0f;
    }
    len = sqrtf(scale);
    scale = size / len;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return len;
}

static __inline__ int IsClear(Object *o, Vec4 *pos)
{
    Vec3 *hero;
    Vec2 dir;
    float dist;

    hero = func_01ACB0();
    dir.x = hero->x - pos->x;
    dir.z = hero->z - pos->z;
    dist = SetLength(&dir, 1.0f);
    return (unsigned char)func_1BFBB8(o, pos, &dir, dist);
}

static __inline__ void AddScaled(Vec4 *out, Vec4 *pos, Vec4 *dir, float s)
{
    float x = dir->x * s;
    float y = dir->y * s;
    float z = dir->z * s;

    out->x = pos->x + x;
    out->y = pos->y + y;
    out->z = pos->z + z;
}

void func_1BFCB8(Object *o)
{
    Vec4 a;
    unsigned char *state;
    Vec2 *target;
    unsigned char side;
    float sign;
    int ok;

    state = o->state;
    target = o->target;
    state[0x92] = 0x5A;
    if (func_083710(o) != 11) {
        func_0835F8(o, 11, 0.15f, 0, 1, 0.0f);
    }
    if (state[0x93] == 0) {
        side = (rand() >> 30) != 0;
    } else {
        side = state[0x93] - 1;
    }
    sign = (float)(side * 2 - 1);
    a.w = 1.0f;
    AddScaled(&a, &o->pos, &o->side, sign);
    ok = func_031200(target, &a, 1);
    if (ok && IsClear(o, &a)) {
        target->x = a.x;
        target->z = a.z;
        state[0x93] = side + 1;
    } else {
        Vec4 b;

        AddScaled(&b, &o->pos, &o->side, -sign);
        if (func_031200(target, &b, 1) && IsClear(o, &b)) {
            target->x = b.x;
            target->z = b.z;
            state[0x93] = side == 0 ? 2 : 1;
        } else if (ok) {
            target->x = a.x;
            target->z = a.z;
            state[0x93] = side + 1;
        } else {
            target->x = b.x;
            target->z = b.z;
            state[0x93] = side + 1;
        }
    }
}
