/* RAC5 role
 * Symbol: func_130E48
 * Name: UpdatePathProgress
 * Kind: descriptive
 * Subsystem: Core / Path following
 * Confidence: high
 * Behavior: Projects the body of one of four slots on the current path and
 *   stores the distance along the path, the segment index and the segment
 *   parameter. When the distance jumps by more than 100 units in both travel
 *   directions, it searches the seven segments around the last one again and
 *   keeps the closest valid projection.
 * Evidence: func_0133B0 finds the closest path point, func_0FAA60 projects a
 *   point on a segment, and func_130DA8 turns a segment index and parameter
 *   into a distance. The results go to three arrays indexed by the slot. The
 *   owner of the four slots is not named by the code.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x130E48; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x130E48 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0x30];
    Vec3 pos;
} Body;

typedef struct {
    char pad0[4];
    float *pts;
    char pad8[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad0[0x40];
    Body *body[4];
    char pad50[0x10];
    float f60[4];
    int f70[4];
    float f80[4];
    unsigned char b90[4];
    char pad94[0xC];
    float fA0;
} Slots;

typedef struct {
    char pad0[0x54];
    Path **path;
    Slots *slots;
} Obj;

extern float fabsf(float x);
extern int func_0133B0(float *out, Path *path, Vec3 *pos, Vec3 *dir, float *best, int *idx, float *t);
extern float func_0FAA60(float *out, float *a, float *b, Vec3 *pos);
extern float func_130DA8(Path *path, int idx, float t);

static inline float DistSq(Vec3 *a, float *b)
{
    float dx = a->x - b[0];
    float dy = a->y - b[1];
    float dz = a->z - b[2];

    return dx * dx + dy * dy + dz * dz;
}

static inline float *ClampRef(float *v, float *lo, float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

void func_130E48(Obj *o, unsigned char i)
{
    Path **pp;
    Slots *s;
    float out[3];
    float best;
    int idx;
    float t;
    float v, lo, hi;
    float res, prev, d;
    float bestT;
    int bestIdx;
    int k;
    int j;
    float *base;
    float bd;
    float dist;

    if (i >= 4) {
        return;
    }
    best = 40000.0f;
    idx = 0;
    t = 0.0f;
    pp = o->path;
    s = o->slots;
    if (!func_0133B0(out, *pp, &s->body[i]->pos, 0, &best, &idx, &t)) {
        return;
    }
    if (idx == 0 && s->b90[i]) {
        idx = (*pp)->count - 1;
        v = func_0FAA60(out, (*pp)->pts + (idx << 2), (*pp)->pts, &s->body[i]->pos);
        lo = 0.0f;
        hi = 1.0f;
        t = *ClampRef(&v, &lo, &hi);
    }
    res = func_130DA8(*pp, idx, t);
    prev = s->f60[i];
    if (prev > 0.0f) {
        d = res - prev;
        if (fabsf(d) > 100.0f && fabsf(res + s->fA0 - prev) > 100.0f && fabsf(d - s->fA0) > 100.0f) {
            bestT = 0.0f;
            bd = 40000.0f;
            bestIdx = -1;
            for (j = -2; j < 5; j++) {
                k = s->f70[i] + j;
                base = (*pp)->pts;
                v = func_0FAA60(out, base + (k << 2), base + (((k + 1) % (*pp)->count) << 2), &s->body[i]->pos);
                if (0.0f <= v && v <= 1.0f) {
                    dist = DistSq(&s->body[i]->pos, out);
                    if (dist < bd) {
                        bd = dist;
                        bestIdx = k;
                        bestT = v;
                    }
                }
            }
            if (bestIdx != -1) {
                idx = bestIdx;
                t = bestT;
            }
            res = func_130DA8(*pp, idx, t);
        }
    }
    s->f60[i] = res;
    s->f70[i] = idx;
    s->f80[i] = t;
}
