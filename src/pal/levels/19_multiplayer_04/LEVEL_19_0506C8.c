/* RAC5 role
 * Symbol: func_0506C8
 * Name: StartScaledPathMotion
 * Kind: descriptive
 * Subsystem: Player / Collision
 * Confidence: high
 * Behavior: Enters motion mode seven with a scaled input limited to 0.16 through 0.64.
 *   Clears the motion vector and sets the two step values to 0.16 and about 0.032.
 * Evidence: SweepMovementAgainstWorld and SweepActorTouches use this routine. Only a
 *   successful FindClosestPathPoint updates the segment and total distance.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0507F0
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

extern int func_0147D8(void *, void *, float *, int *, float *, int, int);
extern float func_04EFE0(void *, int, float);

void func_0506C8(Obj *obj, void *arg, float t)
{
    float buf[4];
    Seg seg;
    float a, b;
    float r;
    Vec3 *pv = &obj->vC98;

    t = t * 0.6f;
    a = 0.32f - t;
    t = t + 0.32f;
    t = t + __builtin_fabsf(a);
    b = 1.28f - t;
    t = t + 1.28f;
    t = t - __builtin_fabsf(b);
    t = t * 0.25f;
    obj->fCD4 = t;
    obj->wCC4 = 7;
    obj->fCB8 = 0.16f;
    obj->fCBC = (0.0222222246f * STEP * STEP);
    obj->vC98.x = 0.0f;
    pv->y = 0.0f;
    pv->z = 0.0f;
    seg.f = obj->fC8C;
    seg.i = obj->wC88;
    if (func_0147D8(buf, arg, obj->pos, &seg.i, &seg.f, 0, 0) != 0) {
        r = func_04EFE0(arg, seg.i, 0.0f);
        obj->fC8C = seg.f;
        obj->wC88 = seg.i;
        obj->fC90 = r;
        obj->fC94 = r + seg.f;
    }
}
