/* Transform the position's X and Z offsets and restore its world origin. */
typedef struct { float x; float y; float z; } Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} PositionOrigin;

extern void *memset(void *d, int c, unsigned int n);
struct Matrix3;
extern void func_128C10(Vec3 *out, const struct Matrix3 *matrix, const Vec3 *in);
extern const struct Matrix3 D_0021CFB0;

void func_198960(void *origin, Vec3 *o)
{
    PositionOrigin *s = origin;
    Vec3 t;
    Vec3 *s2;

    s2 = &s->position;
    memset(&t, 0, 12);
    t.z = o->z - s2->z;
    t.x = o->x - s2->x;
    func_128C10(&t, &D_0021CFB0, &t);
    o->x = s2->x + t.x;
    o->z = s2->z + t.z;
}
