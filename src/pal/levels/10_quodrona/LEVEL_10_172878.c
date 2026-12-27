/* RAC5 role
 * Symbol: func_172878
 * Name: UpdateGiantClankAmmo
 * Kind: descriptive
 * Subsystem: Objects / GiantClankAmmo
 * Confidence: high
 * Behavior: Updates an ammo pickup of the giant Clank fight. A target that
 *   is being removed is forgotten first. State 0 waits until the spawner flag
 *   is cleared; state 1 raises the pickup by up to 2 units, turns it and, when
 *   the player is within 7 units and func_1743A8 allows it, takes the player's
 *   object as target and enters state 2; state 2 moves the pickup along a
 *   cubic curve that ends 4 units above the target while its timer runs down
 *   over 25 frames, then calls func_172D80 and removes the object. It returns
 *   nothing.
 * Evidence: It is the update callback of the original class GiantClankAmmo.
 *   func_124488 is the accepted VEC_MakeScaleMat, func_1220E8 builds a
 *   rotation about the vertical axis, func_172D00 changes the state and
 *   func_07CCA0 removes the object. The effect of func_172D80 is taken to be
 *   the pickup itself from its place in the code.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x173BC8
 */

/* LEVEL_10.REL:0x173BC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Obj Obj;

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
    Vec4 right;
    Vec4 up;
    Vec4 dir;
    Vec4 pos;
} Mat4;

typedef struct {
    char pad_00[0x61];
    unsigned char flags_61;
} Spawner;

typedef struct {
    Spawner *spawner_00;
} Links;

typedef struct {
    Obj *target_00;
    Vec3 start_04;
    Vec3 startSide_10;
    Vec3 endSide_1C;
    Vec3 end_28;
    float rise_34;
    float baseY_38;
    float angle_3C;
} Ammo;

struct Obj {
    Mat4 mat_00;
    char pad_40[5];
    unsigned char state_45;
    char pad_46[0xE];
    Links *links_54;
    Ammo *ammo_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float timer_70;
};

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0x560];
    Obj *object_59C;
} Player;

extern Player D_0023E540;

extern void func_07CCA0(Obj *o, int notify);
extern void func_1220E8(Mat4 *m, float angle);
extern void func_123238(Mat4 *out, Mat4 *a, Mat4 *b);
extern void func_124488(Vec4 *right, Vec4 *up, Vec4 *dir, float x, float y, float z);
extern void func_172D00(Obj *o, unsigned char state);
extern void func_172D80(Obj *o);
extern int func_1743A8(Obj *o);

static __inline__ void CopyVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void SetVec(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Scale(Vec3 *out, Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float DistanceSq(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ float *Clamp(float *v, float *lo, float *hi)
{
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}

static __inline__ void SetVec4(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void SetScale(Mat4 *m, float s)
{
    func_124488(&m->right, &m->up, &m->dir, s, s, s);
    m->dir.w = 0.0f;
    m->up.w = 0.0f;
    m->right.w = 0.0f;
    SetVec4(&m->pos, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void CurvePoint(Vec3 *out, Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, float t)
{
    float u = 1.0f - t;
    float ka = t * t * t;
    float kb = u * 3.0f * t * t;
    float kc = u * 3.0f * u * t;
    float kd = u * u * u;

    Scale(out, a, ka);
    AddScaled(out, out, b, kb);
    AddScaled(out, out, c, kc);
    AddScaled(out, out, d, kd);
}

void func_172878(Obj *o)
{
    Ammo *ammo = o->ammo_58;
    Links *links = o->links_54;
    Player *player;
    Vec3 pos;
    Mat4 turn;
    float t;
    float lo;
    float hi;
    float k;

    if (ammo->target_00 != 0 && (ammo->target_00->flags_64 & 6)) {
        ammo->target_00 = 0;
    }
    switch (o->state_45) {
    case 0:
        if (!(links->spawner_00->flags_61 & 1)) {
            o->state_45 = 1;
            o->flags_64 &= ~0x20;
        }
        break;
    case 1:
        ammo->rise_34 += (1.0f / 25.0f);
        if (ammo->rise_34 > 2.0f) {
            ammo->rise_34 = 2.0f;
        }
        o->mat_00.pos.y = ammo->baseY_38 + ammo->rise_34;
        CopyVec(&pos, (Vec3 *)&o->mat_00.pos);
        SetScale(&o->mat_00, 2.0f);
        ammo->angle_3C += (0.104719765f * STEP);
        if (ammo->angle_3C > 3.1415927f) {
            ammo->angle_3C -= 6.2831855f;
        }
        func_1220E8(&turn, ammo->angle_3C);
        func_123238(&o->mat_00, &turn, &o->mat_00);
        CopyVec((Vec3 *)&o->mat_00.pos, &pos);
        player = &D_0023E540;
        if (func_1743A8(player->object_59C)) {
            if (DistanceSq(&player->pos_30, (Vec3 *)&o->mat_00.pos) < 49.0f) {
                ammo->target_00 = player->object_59C;
                func_172D00(o, 2);
            }
        }
        break;
    case 2:
        if (ammo->target_00 == 0) {
            func_07CCA0(o, 1);
            break;
        }
        o->timer_70 -= 1.0f;
        if (o->timer_70 <= 0.0f) {
            func_172D80(o);
            func_07CCA0(o, 1);
            break;
        }
        t = o->timer_70 / 25.0f;
        lo = 0.0f;
        hi = 1.0f;
        k = *Clamp(&t, &lo, &hi);
        CopyVec(&ammo->end_28, (Vec3 *)&ammo->target_00->mat_00.pos);
        ammo->end_28.y += 4.0f;
        AddScaled(&ammo->endSide_1C, &ammo->end_28, (Vec3 *)&ammo->target_00->mat_00.dir, -5.0f);
        CurvePoint(&pos, &ammo->start_04, &ammo->startSide_10, &ammo->endSide_1C, &ammo->end_28, k);
        CopyVec((Vec3 *)&o->mat_00.pos, &pos);
        break;
    }
}
