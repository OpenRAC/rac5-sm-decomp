/* RAC5 role
 * Symbol: func_1EED20
 * Name: FindObjectByKeyInRange
 * Kind: descriptive
 * Subsystem: World objects / Search
 * Confidence: high
 * Behavior: Collects up to 32 objects within a range of the given object
 *   with func_01CD60 and looks for one whose table entry carries the given
 *   key. It returns the first match, or the nearest match when the third
 *   argument is set, and 0 when there is none.
 * Evidence: The key is compared with the word at 0x20 of the 0x34-byte entry
 *   selected by the object's index byte. The nearest search compares squared
 *   distances from the position at 0x30.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1EED20; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1EED20 */
struct Ent {
    char pad_00[0x20];
    int w_20;
    char pad_24[0x34 - 0x24];
};

struct Pack {
    char pad_00[4];
    struct Ent *p_04;
};

struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[4];
    struct Pack *p_40;
    unsigned char b_44;
};

extern unsigned int func_01CD60(struct Obj **out, int max, float *pos, int kind, int flags, int a, int b, float range);

static __inline__ void CopyVec(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ float DistSq(float *a, float *b)
{
    float dx;
    float dy;
    float dz;

    dx = a[0] - b[0];
    dy = a[1] - b[1];
    dz = a[2] - b[2];
    return dx * dx + dy * dy + dz * dz;
}

struct Obj *func_1EED20(struct Obj *o, int key, int nearest, float range)
{
    struct Obj *list[32];
    float pos[4];
    unsigned int n;
    unsigned int i;
    unsigned int j;
    struct Obj *cand;
    struct Obj *best;
    float bestd;
    float d;

    CopyVec(pos, o->pos);
    n = func_01CD60(list, 0x20, pos, 0xA9, 0x81, 0x10, 0, range);
    if (n == 0) {
        return 0;
    }
    if (nearest != 0) {
        best = 0;
        bestd = 1.0e30f;
        for (i = 0; i < n; i++) {
            cand = list[i];
            if (cand->p_40->p_04[cand->b_44].w_20 == key) {
                d = DistSq(o->pos, cand->pos);
                if (d < bestd) {
                    best = cand;
                    bestd = d;
                }
            }
        }
        return best;
    }
    for (j = 0; j < n; j++) {
        cand = list[j];
        if (cand->p_40->p_04[cand->b_44].w_20 == key) {
            return cand;
        }
    }
    return 0;
}
