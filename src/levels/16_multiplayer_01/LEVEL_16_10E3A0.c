/* RAC5 role
 * Symbol: func_10E3A0
 * Name: HitObjectsInRadius
 * Kind: descriptive
 * Subsystem: Combat / Area damage
 * Confidence: high
 * Behavior: Hits the objects around a point. Collects up to sixteen objects
 *   within a radius, skips the given one, those without a hit handler and
 *   those that func_0383B8 refuses, and calls the hit handler of each with the
 *   damage preset of the given index, its position and the direction from the
 *   point. Passes each result to func_015458 when a table and a slot are
 *   given. Returns the number of objects found.
 * Evidence: func_01AA58 fills the list and takes the radius in the first
 *   float register. The presets are 16-byte rows at D_001CDC28, and the amount
 *   is scaled by D_001E0630 for the kinds 1 and 2. A caller passes a radius of
 *   2 units. That func_0383B8 compares teams is an inference.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x10E3A0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x10E3A0 */
extern float sqrtf(float x);

typedef struct Item Item;
typedef int (*Handler)(float scale, Item *item, int a, int b, float *at, float *dir, Item *skip);

typedef struct Cls {
    char pad_00[0x20];
    Handler handler;
} Cls;

typedef struct Link {
    int first;
} Link;

struct Item {
    char pad_00[0x20];
    float fwd[4];
    float pos[4];
    Cls *cls;
    char pad_44[0x14];
    Link *link;
};

typedef struct Row {
    int mode;
    float scale;
    int a;
    int b;
} Row;

extern Row D_001CDC28[];
extern float D_001E0630;

extern unsigned int func_01AA58(Item **buf, int cap, float *pos, int p6, int p7, int p8, int one, float radius);
extern int func_015538(Item *item);
extern int func_0383B8(const void *actor, const void *other);
extern int func_015458(void *a, int b, Item *item, int result);

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

unsigned int func_10E3A0(float *pos, int idx, Item *skip, int x, int y, int p6, int p7, int p8, float radius)
{
    Item *buf[16];
    float d[4];
    float at[4];
    float fw[4];
    int off;
    unsigned int n;
    unsigned int i;
    Item **p;
    Item *o;
    Cls *cls;
    float *fwd;
    float *atp;
    Row *r;
    float len2;
    float inv;
    float scale;
    int result;

    n = func_01AA58(buf, 0x10, pos, p6, p7, p8, 1, radius);
    i = 0;
    if (i < n) {
        off = idx << 4;
        p = buf;
        do {
            o = *p;
            if (o != skip && o->cls->handler != 0 && (func_015538(o) == 0 || func_0383B8((const void *)(o->link->first), skip) != 0)) {
                fwd = o->fwd;
                Sub3(d, o->pos, pos);
                d[3] = 0.0f;
                len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
                if (len2 < 2.3841858e-07f) {
                    Copy3(d, fwd);
                } else {
                    inv = 1.0f / sqrtf(len2);
                    d[0] = inv * d[0];
                    d[1] = inv * d[1];
                    d[2] = inv * d[2];
                }
                atp = at;
                Copy3(at, o->pos);
                atp[3] = 1.0f;
                fw[3] = 0.0f;
                Copy3(fw, d);
                cls = o->cls;
                if (cls->handler == 0) {
                    result = -1;
                } else {
                    r = (Row *)((char *)D_001CDC28 + off);
                    if (r->mode == 0) {
                        scale = r->scale;
                    } else if (r->mode < 0) {
                        scale = r->scale;
                    } else if (r->mode < 3) {
                        scale = D_001E0630 * r->scale;
                    } else {
                        scale = r->scale;
                    }
                    result = cls->handler(scale, o, r->a, r->b, atp, fw, skip);
                }
                if (x != 0 && y != 0) {
                    func_015458((void *)x, y, o, result);
                }
            }
            i++;
            p++;
        } while (i < n);
    }
    return n;
}
