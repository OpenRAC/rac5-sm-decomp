/* USA LEVEL_01.REL:0x0315C0, 384-byte body.
 * gnu-ee-trial-divpad / gnu-ee-trial links 384 bytes.
 * 19 differing words, first at +0x9C.
 * The pointer form matches through the vector arithmetic. Reopen when one
 * of the two square-root gap words can be exchanged for the original loop-
 * entry gap.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[4];
    char *items;
    char pad08[0xc];
    unsigned short count;
} Group;

typedef struct {
    char pad00[0x10];
    char *link;
} Rec;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Obj;

extern float sqrtf(float);
extern int func_0824E8(Vec3 *out, Obj *o);
extern void func_085168(char *a, Vec3 *lo, Vec3 *hi);
extern void func_11B168(Vec3 *lo, Vec3 *hi, char *item);

static __inline__ void Sub3(Vec3 *dst, Vec3 *src)
{
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

int func_0315C0(Vec3 *lo, Vec3 *hi, Obj *o, Rec *r, Group *g)
{
    Vec3 v;
    float len;
    unsigned int i;

    if (r->link == 0 || func_0824E8(&v, o) == 0)
        return 0;

    Sub3(&v, &o->pos);
    len = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    func_085168(r->link, lo, hi);
    if (g != 0) {
        for (i = 0; i < g->count; i++)
            func_11B168(lo, hi, g->items + i * 16);
    }
    lo->x -= len;
    lo->y -= len;
    lo->z -= len;
    hi->x += len;
    hi->y += len;
    hi->z += len;
    return 1;
}
