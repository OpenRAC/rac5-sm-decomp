/* RAC5 role
 * Symbol: func_16CBD8
 * Name: SeparateObjectPair
 * Kind: descriptive
 * Subsystem: Collision / Separation
 * Confidence: medium
 * Behavior: Given two objects, the vector between them, its squared length
 *   and a wanted distance, it scales the vector to the missing distance and
 *   moves one of the two objects by it. The object farther from the reference
 *   point of its own region is tried first; if the region test refuses the new
 *   position, the other object is moved the opposite way under the same test.
 * Evidence: Both candidate positions are checked by func_0346E8 with the
 *   region pointer of the moved object before the position is stored. The
 *   region record is known only by its two reference coordinates.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16CBD8; one complete USA placement
 */

/* LEVEL_02.REL:0x16CBD8 */
typedef struct { float x, y, z, w; } Vec4;
typedef struct { char pad[0x30]; Vec4 pos; } Body;
typedef struct { char pad[8]; float x; float z; } Coll;
typedef struct { Body *body; Coll *coll; } Obj;

extern void *memset(void *p, int c, unsigned int n);
extern float sqrtf(float x);
extern int func_0346E8(void *a, void *b);

static __inline__ void Copy4(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ float DistSq(Obj *o, float *d)
{
    memset(d, 0, 8);
    d[0] = o->coll->x - o->body->pos.x;
    d[1] = o->coll->z - o->body->pos.z;
    return d[0] * d[0] + d[1] * d[1];
}

void func_16CBD8(Obj *a, Obj *b, float *v, float r, float R)
{
    float dA[2];
    float dB[2];
    float w[3];
    Vec4 t;
    Obj *p0, *p1;
    float distA, distB, d, k;

    distA = DistSq(a, dA);
    distB = DistSq(b, dB);
    d = sqrtf(r);
    k = (R - d) / d;
    v[0] = v[0] * k;
    v[1] = v[1] * k;
    v[2] = v[2] * k;
    if (distA < distB) {
        w[0] = v[0];
        w[1] = v[1];
        w[2] = v[2];
        p1 = a;
        p0 = b;
    } else {
        w[0] = -v[0];
        w[1] = -v[1];
        w[2] = -v[2];
        p1 = b;
        p0 = a;
    }
    Copy4(&t, &p0->body->pos);
    t.x = t.x + w[0];
    t.y = t.y + w[1];
    t.z = t.z + w[2];
    if (!func_0346E8(p0->coll, &t)) {
        Copy4(&t, &p1->body->pos);
        t.x = t.x - w[0];
        t.y = t.y - w[1];
        t.z = t.z - w[2];
        if (func_0346E8(p1->coll, &t)) {
            Copy4(&p1->body->pos, &t);
        }
    } else {
        Copy4(&p0->body->pos, &t);
    }
}
