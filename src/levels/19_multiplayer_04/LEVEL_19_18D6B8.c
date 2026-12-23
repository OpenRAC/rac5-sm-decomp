/* RAC5 role
 * Symbol: func_18D6B8
 * Name: SuckCannonComet_Update
 * Kind: descriptive
 * Subsystem: Weapons / Suck cannon
 * Confidence: high
 * Behavior: Multiplayer version of the update of a suck cannon comet. The
 *   path of the frame is sampled in steps of 0.2 units; on a hit the comet
 *   damages the object or, from weapon level 2 on, the area around it, plays
 *   an effect and a sound, and either bounces (at most three times) or is
 *   removed. Without a hit it advances and its matrix turns around its axis.
 *   The comet grows to its full scale and is removed after 30 frames.
 * Evidence: It is the update callback of the class SuckCannonComet and has
 *   the same code as LEVEL_01:0x1DBE68, except for the level limit and the
 *   damage kinds 1 and 2, which are multiplied by the frame scale D_001E07B0.
 *   The same function in OpenRAC/rac-sac-decomp is named
 *   SuckCannonCometShared_Update.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x18D6B8; one complete USA placement
 */

/* LEVEL_19.REL:0x18D6B8 */
typedef struct Moby Moby;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4 __attribute__((aligned(16)));

typedef struct {
    VEC4 right;
    VEC4 forward;
    VEC4 up;
    VEC4 pos;
} MATRIX4;

typedef int (*HitFn)(float damage, Moby *target, int a, int b, const VEC3 *pos, const VEC4 *dir, Moby *source);

typedef struct {
    char pad_00[0x28];
    float radius;               /* 0x28 */
    char pad_2C[0x8];
} MobyForm;

typedef struct {
    char pad_00[0x4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x18];
    HitFn hit;                  /* 0x20 */
    char pad_24[0x18];
    unsigned char formCount;    /* 0x3C */
} MobyType;

typedef struct {
    char pad_00[0x59C];
    Moby *moby;                 /* 0x59C */
} PLAYER;

typedef struct {
    PLAYER *player;             /* 0x00 */
    Moby *owner;                /* 0x04 */
    float scale;                /* 0x08 */
    float fullScale;            /* 0x0C */
    VEC3 dir;                   /* 0x10 */
    float speed;                /* 0x1C */
    VEC3 axis;                  /* 0x20 */
    float spin;                 /* 0x2C */
    Moby *ignored[3];           /* 0x30 */
    unsigned int level;         /* 0x3C */
    unsigned char ghostFrames;  /* 0x40 */
    unsigned char age;          /* 0x41 */
    unsigned char canBounce;    /* 0x42 */
    unsigned char bounces;      /* 0x43 */
} CometVars;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    float field_3C;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x13];
    CometVars *vars;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
};

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
    int kind;                   /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct {
    int mode;                   /* 0x00 */
    float value;                /* 0x04 */
    int a;                      /* 0x08 */
    int b;                      /* 0x0C */
} DamageInfo;

typedef struct {
    char pad_00[0x14];
    float volume;               /* 0x14 */
    float pitch;                /* 0x18 */
    float near;                 /* 0x1C */
    float far;                  /* 0x20 */
} Sound;

extern DamageInfo D_001CEE28[];
extern float D_001E07B0;

extern float sqrtf(float x);
extern void func_0D9350(unsigned int index, const VEC3 *pos);
extern Sound *func_0217D0(unsigned int index);
extern void func_073660(Moby *moby, Sound *sound, void *handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float volume, float pitch, float near, float far);
extern void func_073440(const Moby *moby, VEC3 *out, int follow, int drift);
extern int func_015320(PLAYER *player, int wanted, Moby *moby, int mode);
extern void func_06F9A8(Moby *moby, int notify);
extern void func_103530(MATRIX4 *out, const VEC3 *axis, float angle);
extern void func_104488(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern int func_01F7C0(float radius, float *distance, VEC3 *point, CollSurfaceInfo *hit, const VEC3 *center,
                       int include, int exclude);
extern unsigned int func_10EA40(const VEC3 *pos, float radius, int index, Moby *skip, PLAYER *player, int gadget,
                                int formFlags, int typeFlags, int ignoreFlags);
extern long func_065200(Moby *moby);
extern void func_065418(Moby *moby, int index, int a, int b, float amount);
extern void func_18E278(Moby *moby);

static __inline__ void PlaySound(Moby *moby, Sound *sound)
{
    if (sound != 0)
        func_073660(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 2.384185791015625e-07f)) {
        float len = sqrtf(lenSq);
        float s = length / len;

        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

static __inline__ void Normalize(VEC4 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 2.384185791015625e-07f)) {
        float s = 1.0f / sqrtf(lenSq);

        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

static __inline__ int DamageMoby(Moby *target, int damageId, const VEC3 *pos, const VEC4 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *p;
    float f;

    type = target->type;
    if (type->hit == 0)
        return -1;
    p = &D_001CEE28[damageId];
    switch (p->mode) {
    case 0:
        f = p->value;
        break;
    case 1:
    case 2:
        f = D_001E07B0 * p->value;
        break;
    default:
        f = p->value;
        break;
    }
    return type->hit(f, target, p->a, p->b, pos, dir, source);
}

void func_18D6B8(Moby *moby)
{
    CollSurfaceInfo info;
    VEC3 hitPos;
    VEC3 next;
    VEC3 targetPos;
    VEC4 dir;
    MATRIX4 spin;
    float hitTime;
    CometVars *vars = moby->vars;
    float radius;
    int steps;
    int i;
    int result;

    vars->age++;
    if (vars->age < 2)
        return;

    moby->timer += 1.0f;
    if (moby->timer > 30.00059700012207f) {
        if (vars->level >= 2) {
            func_0D9350(6, &moby->pos);
            PlaySound(moby, func_0217D0(5));
        } else {
            func_0D9350(7, &moby->pos);
            PlaySound(moby, func_0217D0(3));
        }
        func_06F9A8(moby, 1);
        return;
    }

    radius = 0.5f;
    if (moby->type->formCount != 0) {
        if (moby->type->forms[moby->form].radius != 0.0f)
            radius = moby->type->forms[moby->form].radius;
        AddScaled(&moby->pos, &moby->pos, (VEC3 *)&moby->forward, radius * vars->scale);
    }

    if (vars->ghostFrames != 0)
        vars->ghostFrames--;

    steps = (int)(vars->speed / 0.2f + 1.0f);
    if (vars->ghostFrames == 0) {
        for (i = 0; i < steps; i++) {
            float t = (float)(i + 1) * vars->speed / (float)steps;

            AddScaled(&next, &moby->pos, &vars->dir, t);
            if (func_01F7C0(0.2f, &hitTime, &hitPos, &info, &next, 0x28, 0)) {
                if (info.kind == 2 && (info.moby == vars->player->moby || info.moby == vars->owner))
                    continue;

                if (info.kind == 2 && info.moby->type->hit != 0) {
                    func_073440(info.moby, &targetPos, 0, 0);
                    if (vars->level >= 2 && vars->bounces == 0) {
                        func_10EA40(&moby->pos, 1.5f, vars->level + 0xC6, moby, vars->player, 0xC, 0x129, 0x101, 0x36);
                        CopyVec3((VEC3 *)&dir, &vars->dir);
                        dir.w = 1.0f;
                        result = DamageMoby(info.moby, vars->level + 0xB6, &moby->pos, &dir, moby);
                        func_015320(vars->player, 0xC, info.moby, result);
                        func_0D9350(6, &targetPos);
                        PlaySound(moby, func_0217D0(5));
                    } else {
                        CopyVec3((VEC3 *)&dir, &vars->dir);
                        dir.w = 1.0f;
                        result = DamageMoby(info.moby, vars->bounces != 0 ? vars->level + 0xBE : vars->level + 0xB6, &moby->pos, &dir, moby);
                        func_015320(vars->player, 0xC, info.moby, result);
                        func_0D9350(7, &targetPos);
                        PlaySound(moby, func_0217D0(3));
                    }
                    if (vars->level != 0 && func_065200(info.moby))
                        func_065418(info.moby, vars->level + 0xCF, 0, 0, 0.0f);
                } else if (vars->level >= 2 && vars->bounces == 0) {
                    func_10EA40(&moby->pos, 1.5f, vars->level + 0xC6, moby, vars->player, 0xC, 0x129, 0x101, 0x36);
                    func_0D9350(6, &moby->pos);
                    PlaySound(moby, func_0217D0(5));
                } else {
                    func_0D9350(7, &moby->pos);
                    PlaySound(moby, func_0217D0(3));
                }

                if (vars->canBounce != 0 && vars->bounces < 3) {
                    func_18E278(moby);
                    vars->bounces++;
                    goto grow;
                }
                func_06F9A8(moby, 1);
                return;
            }
        }
    } else {
        AddScaled(&next, &moby->pos, &vars->dir, vars->speed);
    }

    func_103530(&spin, &vars->axis, vars->spin);
    Normalize(&moby->up);
    Cross(&moby->right, &moby->forward, &moby->up);
    moby->right.w = 0.0f;
    Normalize(&moby->right);
    Cross(&moby->forward, &moby->up, &moby->right);
    moby->forward.w = 0.0f;
    func_104488((MATRIX4 *)moby, (MATRIX4 *)moby, &spin);
    CopyVec3(&moby->pos, &next);

grow:
    if (vars->scale < vars->fullScale) {
        vars->scale += 0.30000001192092896f;
        if (vars->scale > vars->fullScale)
            vars->scale = vars->fullScale;
    }
    SetLength(&moby->up, vars->scale);
    SetLength(&moby->forward, vars->scale);
    SetLength(&moby->right, vars->scale);

    if (moby->type->formCount != 0)
        AddScaled(&moby->pos, &moby->pos, (VEC3 *)&moby->forward, radius * -vars->scale);
}
