/* RAC5 role
 * Symbol: func_135B18
 * Name: DrawTrailPair
 * Kind: inferred
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Reserves space for two elements with func_13ECD8 and does
 *   nothing when that fails. For each of the two trail elements it combines
 *   the element's matrix with a base matrix, moves the current pair of end
 *   points to the previous pair, takes the new pair from the third and fourth
 *   rows of the result, updates the trail record with func_13EB68 and lets
 *   func_0D0728 append its geometry. Finally it reports the two elements to
 *   func_13ECF8.
 * Evidence: func_13ECD8 forwards the count to an allocator that returns the
 *   current output address or 0, and func_0D0728 returns the advanced address
 *   used by the next element. The width passed is base + scale * 0, since the
 *   offset is always zero here; what the trails belong to is not identified.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x135B18, LEVEL_21.REL + 0x135B18; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x135B18 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 row[4];
} Matrix43;

typedef struct {
    char link[0x30];
    Vec3 q[4];
} Trail;

typedef struct {
    char pad00[0x60];
    Trail trail;
    char padC0[8];
} Elem;

typedef struct {
    void *src;
    char pad004[0x204 - 4];
    Elem e[2];
} Glob;

typedef struct {
    char pad00[8];
    float base;
    float scale;
    char rest[1];
} Cfg;

extern Glob D_002F4F88;
extern Cfg D_0015E030;

extern int func_13ECD8(int count);
extern void func_0E9728(Matrix43 *out, void *src);
extern void func_0EC3A0(Matrix43 *out, void *a, Matrix43 *b);
extern void func_13EB68(Trail *trail, Cfg *cfg, float t);
extern int func_0D0728(int cursor, Trail *trail, void *cfg, int n, Vec3 *c, Vec3 *d, Vec3 *e, Vec3 *f, float width);
extern void func_13ECF8(Cfg *cfg, int count);

void func_135B18(void)
{
    Matrix43 w;
    Matrix43 m;
    int cursor;
    float t;
    int i;

    cursor = func_13ECD8(2);
    if (cursor != 0) {
        t = 0.0f;
        for (i = 0; i < 2; i++) {
            Trail *p = &D_002F4F88.e[i].trail;
            Vec3 *cur;
            Vec3 *tip;

            func_0E9728(&w, D_002F4F88.src);
            func_0EC3A0(&m, &D_002F4F88.e[i], &w);
            cur = &p->q[2];
            tip = &p->q[3];
            p->q[0].x = cur->x;
            p->q[0].y = cur->y;
            p->q[0].z = cur->z;
            p->q[1].x = tip->x;
            p->q[1].y = tip->y;
            p->q[1].z = tip->z;
            cur->x = m.row[3].x;
            cur->y = m.row[3].y;
            cur->z = m.row[3].z;
            tip->x = m.row[2].x;
            tip->y = m.row[2].y;
            tip->z = m.row[2].z;
            func_13EB68(p, &D_0015E030, t);
            cursor = func_0D0728(cursor, p, D_0015E030.rest, 2, &m.row[0], &m.row[1], &m.row[2], cur,
                                 D_0015E030.base + D_0015E030.scale * t);
        }
        func_13ECF8(&D_0015E030, 2);
    }
}
