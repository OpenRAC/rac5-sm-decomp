/* LEVEL_24:0x072200 -- placement copy of LEVEL_04_07A7A0.c: spawns an effect record from a parameter block, a position and a direction. */
typedef struct {
    float x;
    float y;
    float z;
} Vec07A7A0;

typedef struct {
    int w0;
    float f4;
    float f8;
    float fC;
} Params07A7A0;

struct Effect;

typedef struct {
    void (*fn)(struct Effect *);
    char pad4[4];
    int p8;
    Vec07A7A0 pos;
    char pad18_[0];
    float f18;
    unsigned int col;
    Vec07A7A0 tgt;
    float f2C;
    void *owner;
} Fx07A7A0;

extern unsigned short D_00263CB4;
extern Fx07A7A0 *func_08C9C8(int a, int b, int c, int d);
extern void func_0724D0(struct Effect *effect);

static inline void scale3(Vec07A7A0 *d, Vec07A7A0 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline void copy3(Vec07A7A0 *d, Vec07A7A0 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void add3(Vec07A7A0 *d, Vec07A7A0 *a, Vec07A7A0 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

void func_072200(void *obj, Params07A7A0 *a, Vec07A7A0 *pos, Vec07A7A0 *dir)
{
    Vec07A7A0 tmp;
    Fx07A7A0 *e = ((Fx07A7A0 * (*)(int a, int b, int c, int d, int e))func_08C9C8)(1, 1, D_00263CB4, 0, 0);

    if (e != 0) {
        e->p8 = a->w0;
        e->col = a->w0 & 0xFFFFFF;
        e->fn = func_0724D0;
        e->f18 = a->f4;
        e->f2C = a->f4 + a->f4 * a->fC;
        e->owner = obj;
        scale3(&tmp, dir, a->f8);
        copy3(&e->pos, pos);
        add3(&e->tgt, pos, &tmp);
    }
}
