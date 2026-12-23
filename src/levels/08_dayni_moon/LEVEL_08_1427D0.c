/* RAC5 role
 * Symbol: func_1427D0
 * Name: TouchObjectsNearPoints
 * Kind: inferred
 * Subsystem: Weapons / Melee contact
 * Confidence: medium
 * Behavior: For each of two points collects up to 32 objects within 0.25,
 *   skips one given object and stops at the first object already listed in the
 *   record. For every other object it plays a sound, calls the configured
 *   callback when the object's class has a handler, spawns an effect at the
 *   point and sets the byte at 0xC9 of the record. Returns 1 when a callback
 *   answered 4 or an object has kind 4, otherwise 0.
 * Evidence: func_01CD60 fills the list around a point, func_1429F0 forwards
 *   to a sound call and func_1427B0 starts effect 14 at the point. The meaning
 *   of kind 4 is still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1427D0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1427D0 */
typedef struct Cb {
    char pad0[0x20];
    int fn;
    char pad24[0x1B];
    unsigned char kind;
} Cb;

typedef struct Obj {
    char pad0[0x40];
    Cb *cb;
} Obj;

typedef struct Cfg {
    char pad0[8];
    int (*hit)(int x, Obj *o, float *p);
    int f0C;
} Cfg;

typedef struct Reg {
    Obj *arr[48];
    char padC0[6];
    unsigned char cnt;
    char padC7[2];
    unsigned char seen;
} Reg;

extern int func_01CD60(Obj **out, int max, float *pos, int a, int b, int c, int d, float r);
extern void func_1429F0(int a0);
extern void func_1427B0(int a0, float *pos);

static __inline__ void Set4(float *d, const float *s, float w)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = w;
}

static __inline__ unsigned char AddPoint(int x, const float *s)
{
    float v[4];

    Set4(v, s, 1.0f);
    func_1427B0(x, v);
    return 1;
}

int func_1427D0(int owner, int x, Obj *skip, float (*pts)[3], Cfg *cfg)
{
    Obj *list[32];
    unsigned k;
    unsigned i;
    unsigned j;
    unsigned n;
    int res;
    Reg *reg = (Reg *)owner;

    res = 0;
    for (k = 0; k < 2; k++) {
        n = func_01CD60(list, 0x20, pts[k], 0x129, 0x101, cfg->f0C, 1, 0.25f);
        for (i = 0; i < n; i++) {
            if (list[i] == skip) continue;
            for (j = 0; j < reg->cnt; j++) {
                if (reg->arr[j] == list[i]) goto next;
            }
            func_1429F0(x);
            if (list[i]->cb->fn) {
                if (cfg->hit(x, list[i], pts[k]) == 4) res = 1;
            }
            reg->seen = AddPoint(x, pts[k]);
            if (list[i]->cb->kind == 4) res = 1;
        }
next:;
    }
    return res;
}
