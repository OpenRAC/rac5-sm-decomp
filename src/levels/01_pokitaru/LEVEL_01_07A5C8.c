/* RAC5 role
 * Symbol: func_07A5C8
 * Name: EmitSegmentSteps
 * Kind: descriptive
 * Subsystem: Effects / Segment emitter
 * Confidence: high
 * Behavior: Resets an effect object, fills its segment record with the two
 *   end points, a source position and height, the scale, the step 255 divided
 *   by the requested count and two copied settings, then measures the distance
 *   between the end points. From the length times a density value it derives a
 *   step count of at least two and calls the emit helper with evenly spaced
 *   parameters from zero to one.
 * Evidence: func_108D60 resets the object and func_108D80 receives the
 *   parameter for every step. The meaning of the two copied words and the
 *   class of the object are not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x07A5C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x07A5C8 */
extern float sqrtf(float x);
extern void func_108D60(void *o, void *);
extern void func_108D80(void *o, float *t, int z);

typedef struct {
    char pad[0x14];
    float *p1;
    float *p0;
    float x;
    float y;
    unsigned int step;
    int w;
    int w2;
    float len;
    float z;
    float scale;
    unsigned char flag;
} Sub;

typedef struct {
    char pad0[0x14];
    Sub sub;
} Rec;

void func_07A5C8(Rec *o, int unused, float *p1, float *p0, unsigned int div, float *src, float scale)
{
    float d[3];
    int t;
    float ft;
    float len;
    float l2;
    float inv;
    float rt;
    float step;
    int n;
    int i;
    Sub *r;

    ((void (*)(void *o))func_108D60)(o);
    r = &o->sub;

    r->p1 = p1;
    r->p0 = p0;
    r->x = src[0];
    r->y = src[1];
    r->len = 0.0f;
    r->z = src[5];
    r->scale = scale;
    r->w = *(int *)&src[2];
    r->w2 = *(int *)&src[3];
    r->step = 255 / div;
    r->flag = 0;

    d[0] = p0[0] - p1[0];
    d[1] = p0[1] - p1[1];
    d[2] = p0[2] - p1[2];
    l2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (l2 < 2.384185791015625e-07f) {
        len = r->len;
    } else {
        rt = sqrtf(l2);
        inv = 1.0f / rt;
        d[0] *= inv;
        d[1] *= inv;
        d[2] *= inv;
        len = rt;
    }
    n = (int)(len * src[4]) + 1;
    if (n <= 1) {
        n = 2;
    }
    step = 1.0f / (float)n;
    for (i = 0; i <= n; i++) {
        ft = (float)i * step;
        t = *(int *)&ft;
        func_108D80(o, (float *)&t, 0);
    }
}
