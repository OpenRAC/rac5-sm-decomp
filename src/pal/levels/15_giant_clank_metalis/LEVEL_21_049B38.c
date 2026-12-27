/* RAC5 role
 * Symbol: func_049B38
 * Name: StartRailKnockback
 * Kind: descriptive
 * Subsystem: Player / Grind rails
 * Confidence: high
 * Behavior: Multiply the incoming speed by 0.6 and clamp the result to 0.16 through 0.32.
 *   Enter rail state 7, clear the motion vector and set a 2/25 s interval. Update the
 *   path position if a nearby point is found.
 * Evidence: SweepActorTouches passes the travel length after a hit. FindClosestPathPoint
 *   supplies the segment and UpdateGrindRail negates the stored speed.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x049C30
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 { float x, y, z; } Vec3;

typedef struct Seg {
    int i;
    float f;
} Seg;

typedef struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad1[0xC88 - 0x3C];
    int wC88;
    float fC8C;
    float fC90;
    float fC94;
    Vec3 vC98;
    char pad2[0xCB8 - 0xCA4];
    float fCB8;
    float fCBC;
    char pad3[0xCC4 - 0xCC0];
    int wCC4;
    char pad4[0xCD4 - 0xCC8];
    float fCD4;
} Obj;

extern int func_012E48(void *, void *, float *, int *, float *, int, int);
extern float func_048358(void *, int, float);

void func_049B38(Obj *obj, void *arg, float t)
{
    float buf[4];
    Seg seg;
    float a, b;
    float r;
    Vec3 *pv = &obj->vC98;

    t = t * 0.6f;
    a = 0.16f - t;
    t = t + 0.16f;
    t = t + __builtin_fabsf(a);
    b = 0.64f - t;
    t = t + 0.64f;
    t = t - __builtin_fabsf(b);
    t = t * 0.25f;
    obj->fCD4 = t;
    obj->wCC4 = 7;
    obj->fCB8 = (2.0f / 25.0f);
    obj->fCBC = (0.005555556155741215f * STEP * STEP);
    obj->vC98.x = 0.0f;
    pv->y = 0.0f;
    pv->z = 0.0f;
    seg.f = obj->fC8C;
    seg.i = obj->wC88;
    if (func_012E48(buf, arg, obj->pos, &seg.i, &seg.f, 0, 0) != 0) {
        r = func_048358(arg, seg.i, 0.0f);
        obj->fC8C = seg.f;
        obj->wC88 = seg.i;
        obj->fC90 = r;
        obj->fC94 = r + seg.f;
    }
}
