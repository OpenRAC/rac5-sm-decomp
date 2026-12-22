/* RAC5 role
 * Symbol: func_0307A0
 * Name: MoveActorOrFaceTarget
 * Kind: descriptive
 * Subsystem: Actor movement / Steering
 * Confidence: medium
 * Behavior: Runs the move helper for the actor. When the helper returns 0,
 *   builds the flat, normalised direction from the actor to the tracked
 *   position and turns the actor's heading toward it, then returns 0. When the
 *   helper returns 2, returns 1 if the actor moved at most 0.3 units on X and
 *   Z during the call. All other results give 0.
 * Evidence: func_02FE48 steers the actor or restarts its action, func_01A0E0
 *   returns the tracked position, and func_013898 steps the damped heading
 *   toward a direction. The meaning of result 2 is inferred from the distance
 *   test that follows it.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0307A0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0307A0 */
typedef struct Col {
    unsigned char c[4];
} Col;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Obj {
    char pad_00[0x30];
    Vec4 pos;
} Obj;

typedef struct Turn {
    char pad_00[8];
    float vx;
    float vz;
} Turn;

extern float sqrtf(float x);
extern int func_02FE48(void *m, void *actor, float *other, Col s, unsigned long flags);
extern char *func_01A0E0(void);
extern void func_013898(Obj *h, float *vx, float *vz, float *target, float *k);

static __inline__ void Copy4(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static __inline__ void Flat(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = 0.0f;
    out[2] = a[2] - b[2];
}

static __inline__ void Norm2(float *v)
{
    float one = 1.0f;
    float len = v[0] * v[0] + v[2] * v[2];

    if (len < 2.3841858e-07f) {
        return;
    }
    len = one / sqrtf(len);
    v[0] = len * v[0];
    v[2] = len * v[2];
}

int func_0307A0(Turn *a, Obj *o, float *c, Col col, int flags)
{
    float start[4];
    Col col2;
    float dir[3];
    int r;

    Copy4(start, &o->pos.x);
    col2 = col;
    r = ((int (*)(void *, void *, float *, Col, int))func_02FE48)(a, o, c, col2, flags);
    if (r == 0) {
        Vec3 *p = (Vec3 *)func_01A0E0();

        Flat(dir, &p->x, &o->pos.x);
        Norm2(dir);
        func_013898(o, &a->vx, &a->vz, dir, c + 3);
        return 0;
    }
    if (r == 2) {
        float dx = start[0] - o->pos.x;
        float dz = start[2] - o->pos.z;

        return dx * dx + dz * dz <= 0.09f;
    }
    return 0;
}
