/* RAC5 role
 * Symbol: func_12CED8
 * Name: DamageObjectsInRadius
 * Kind: descriptive
 * Subsystem: Combat / Area damage
 * Confidence: high
 * Behavior: Calls the hit callback of every object within a radius of a
 *   point, except the given one and objects that func_0161A0 and func_039F50
 *   exclude. Each callback gets the damage, element and hit class of one entry
 *   of the attack table, the object position and the direction from the point.
 *   Damage of kind 2 is halved. When a receiver is given, the result of each
 *   callback is reported to it. Returns the number of objects found.
 * Evidence: func_01B980 collects up to 16 objects around the point with the
 *   three filter arguments and the radius, D_00207C58 is the attack damage
 *   table, and func_0160C8 receives the two words of the receiver, the object
 *   and the result. The rules behind func_0161A0 are not described here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x12CED8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x12CED8 */
extern float sqrtf(float x);

typedef struct Item Item;
typedef int (*Handler)(float scale, Item *item, int a, int b, float *pos, float *dir, Item *skip);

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

typedef struct DamageInfo {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

/* The attack damage table: 259 entries of 16 bytes (kind, damage, element, hit class). */
extern DamageInfo D_00207C58[];

extern unsigned int func_01B980(Item **buf, int cap, float *pos, int p6, int p7, int p8, int one, float radius);
extern int func_0161A0(Item *item);
extern int func_039F50(int first, Item *skip);
extern int func_0160C8(void *a, int b, Item *item, int result);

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

unsigned int func_12CED8(float *pos, int idx, Item *skip, int x, int y, int p6, int p7, int p8, float radius)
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
    DamageInfo *r;
    float len2;
    float inv;
    float scale;
    int result;

    n = func_01B980(buf, 0x10, pos, p6, p7, p8, 1, radius);
    i = 0;
    if (i < n) {
        off = idx << 4;
        p = buf;
        do {
            o = *p;
            if (o != skip && o->cls->handler != 0 && (func_0161A0(o) == 0 || func_039F50(o->link->first, skip) != 0)) {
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
                    r = (DamageInfo *)((char *)D_00207C58 + off);
                    if (r->kind < 0) {
                        scale = r->damage;
                    } else if (r->kind < 2) {
                        scale = r->damage;
                    } else if (r->kind == 2) {
                        scale = r->damage * 0.5f;
                    } else {
                        scale = r->damage;
                    }
                    result = cls->handler(scale, o, r->element, r->hitClass, atp, fw, skip);
                }
                if (x != 0 && y != 0) {
                    func_0160C8((void *)x, y, o, result);
                }
            }
            i++;
            p++;
        } while (i < n);
    }
    return n;
}
