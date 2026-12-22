/* RAC5 role
 * Symbol: func_1946B0
 * Name: IsGroundMissingAhead
 * Kind: descriptive
 * Subsystem: Physics / Ground probe
 * Confidence: medium
 * Behavior: Builds a point from the position of the object plus its
 *   direction vector scaled by the argument and 0.2 in y, and probes the
 *   ground below it with flag 8 of the related record set during the call.
 *   Returns 1 when the returned depth is above 0.4, or when nothing is found
 *   while the global counter equals 0x18. Returns 0 otherwise.
 * Evidence: func_01E7C0 receives the depth output, a hit record, the point,
 *   a collision mask of 8 and the height above the level D_001FB604.
 *   D_001EB570 is compared with 0x18 only when the probe fails; what the
 *   counter and flag 8 mean is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1946B0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1946B0 */
typedef struct St { char pad[0x10]; int a; int b; } St;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Sub { char pad[0xC]; unsigned short flags; } Sub;
typedef struct Obj {
    char pad0[0x20];
    Vec3 v20;
    char padx[4];
    Vec3 v30;
    char pad1[0x58 - 0x3C];
    Sub *p58;
} Obj;
extern float D_001FB604[1];
extern const int D_001EB570;
extern int func_01E7C0(float *t, St *st, Vec3 *l, int a, int b, float f);

static inline void VScale(Vec3 *d, Vec3 *a, float s)
{
    d->x = s * a->x;
    d->y = s * a->y;
    d->z = s * a->z;
}

static inline void VAdd(Vec3 *d, Vec3 *a)
{
    d->x += a->x;
    d->y += a->y;
    d->z += a->z;
}

int func_1946B0(Obj *o, float s)
{
    St st;
    Vec3 l;
    Vec4 depth;
    Sub *sub;
    unsigned char r;

    st.b = 0;
    st.a = 0;
    depth.x = 0.0f;
    VScale(&l, &o->v20, s);
    l.y += 0.2f;
    VAdd(&l, &o->v30);
    sub = o->p58;
    sub->flags |= 8;
    r = func_01E7C0(&depth.x, &st, &l, 8, 0, l.y - D_001FB604[0]);
    sub->flags &= ~8;
    if (depth.x > 0.4f || (r == 0 && D_001EB570 == 0x18))
        return 1;
    return 0;
}
