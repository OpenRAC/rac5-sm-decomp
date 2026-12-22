/* RAC5 role
 * Symbol: func_130148
 * Name: SampleKeyframe
 * Kind: descriptive
 * Subsystem: Animation / Keyframe interpolation
 * Confidence: high
 * Behavior: Takes a frame index, clamped at zero, and a time offset, and
 *   blends that frame with the next one. The factor is the offset times the
 *   rate stored in the first frame. It writes a blended position, a blended
 *   direction scaled to unit length and a third blended vector. When the
 *   blended direction is almost zero the direction of the first frame is
 *   copied instead.
 * Evidence: Frames are 0x38 bytes with three vectors at 0x0, 0xC and 0x18
 *   and the rate at 0x30, and the direction length goes through sqrtf. The
 *   meaning of the third vector is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x130148, LEVEL_21.REL + 0x130148; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x130148 */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 p;
    Vec3 q;
    Vec3 r;
    char pad_24[0xC];
    float rate;
    char pad_34[4];
} Frame;

typedef struct {
    int index;
    float t;
} Cursor;

typedef struct {
    Frame *frames;
} Track;

static __inline__ void Lerp(Vec3 *o, const Vec3 *a, const Vec3 *b, float f, float g)
{
    o->x = a->x * g + b->x * f;
    o->y = a->y * g + b->y * f;
    o->z = a->z * g + b->z * f;
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Normalize3Or(Vec3 *v, const Vec3 *fallback)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.384185791015625e-07f) {
        Copy3(v, fallback);
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

void func_130148(Vec3 *p, Vec3 *q, Vec3 *r, Track *track, Cursor *cur)
{
    Frame *a;
    Frame *b;
    int i;
    float f;
    float g;

    i = cur->index;
    if (i <= 0) {
        i = 0;
    }
    a = &track->frames[i];
    b = &track->frames[i + 1];
    f = cur->t * a->rate;
    g = 1.0f - f;
    Lerp(p, &a->p, &b->p, f, g);
    Lerp(r, &a->r, &b->r, f, g);
    Lerp(q, &a->q, &b->q, f, g);
    Normalize3Or(q, &a->q);
}
