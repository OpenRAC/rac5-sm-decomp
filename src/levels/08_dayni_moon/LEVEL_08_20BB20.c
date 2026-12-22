/* RAC5 role
 * Symbol: func_20BB20
 * Name: MoveAndSnapToSurface
 * Kind: descriptive
 * Subsystem: Physics / Movement
 * Confidence: medium
 * Behavior: While the airborne value of the first record is positive it only
 *   adds the delta to the object's position. Otherwise it probes with
 *   func_020EE8 at the new horizontal position; when a permitted surface lies
 *   within 0.3 units minus the vertical delta, it moves the object there,
 *   lowers it by the measured distance, records contact state 5 or 6 and
 *   optionally returns two surface words through the last parameter. Without a
 *   usable surface it adds the full delta and clears that output. It always
 *   returns 1.
 * Evidence: The distance written by func_020EE8 is compared with the limit
 *   and subtracted from the object's height, and hits with flag 4 are passed
 *   to func_20A9B0, which realigns two frames to the hit normal. The fourth
 *   parameter is never read, and the meaning of states 5 and 6 is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x20BB20; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x20BB20 */
typedef struct V3 {
    float x, y, z;
} V3;

typedef struct A {
    unsigned char pad0[0x3C];
    float air;
    int contact;
} A;

typedef struct B {
    unsigned char pad0[0x30];
    V3 pos;
} B;

typedef struct Hit {
    V3 normal;
    union {
        unsigned short h;
        unsigned char b;
    } fl;
    unsigned char pad1E[2];
    int w20;
    int w24;
} Hit;

extern float D_0027E984;
extern int func_020EE8(float *dist, Hit *hit, V3 *v, int mask, int skip, float y);
extern void func_20A9B0(A *a, B *b, Hit *hit);

static __inline__ void CopyV3(V3 *d, const V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddTo(V3 *d, const V3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static __inline__ void AddXZ(V3 *out, const V3 *p, const V3 *d)
{
    out->x = p->x + d->x;
    out->z = p->z + d->z;
}

static __inline__ unsigned char Probe(float *dist, Hit *hit, V3 *v, float y)
{
    return func_020EE8(dist, hit, v, 0x838, 0, y);
}

int func_20BB20(A *a, B *b, V3 *d, int unused, int *out)
{
    V3 v;
    Hit hit;
    float dist;
    float lim;

    if (a->air > 0.0f) {
        AddTo(&b->pos, d);
        if (out) {
            *out = 0;
        }
        return 1;
    }
    AddXZ(&v, &b->pos, d);
    v.y = b->pos.y;
    lim = 0.3f - d->y;
    if (Probe(&dist, &hit, &v, b->pos.y - D_0027E984)
        && ((hit.fl.b ^ 1) & 1)
        && dist <= lim) {
        if (hit.fl.h & 4) {
            a->contact = 5;
            func_20A9B0(a, b, &hit);
        } else {
            a->contact = 6;
        }
        CopyV3(&b->pos, &v);
        b->pos.y -= dist;
        if (out) {
            out[0] = hit.w24;
            out[1] = hit.w20;
        }
        return 1;
    }
    if (out) {
        *out = 0;
    }
    AddTo(&b->pos, d);
    return 1;
}
