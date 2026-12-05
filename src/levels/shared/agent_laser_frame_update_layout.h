/* Agent Lasers update. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    Vec3 position;
} LaserUnit;

typedef struct {
    char pad_00[0xC];
    float speed;
    LaserUnit *units[5];
} LaserState;

typedef struct {
    char pad_00[0x20];
    Vec3 axis;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0x58 - 0x46];
    LaserState *laser;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
} Obj;

extern void func_141C40(Obj *obj);
extern void func_141B80(Obj *obj);
extern void func_141690(Obj *obj);
extern int func_141748(Obj *obj);

static __inline__ void scale(Vec3 *out, const Vec3 *in, float factor)
{
    out->x = factor * in->x;
    out->y = factor * in->y;
    out->z = factor * in->z;
}

static __inline__ void add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}
