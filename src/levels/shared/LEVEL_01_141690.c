/* LEVEL_01:0x141690 -- spreads the object's scaled extent around its position into the two end points of the linked segment. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;
typedef struct { char pad00[0x0C]; Vec3 a; char pad18[8]; Vec3 b; } Seg;
typedef struct { Seg *seg; } Link;
typedef struct { char pad00[0x20]; Vec3 half; char pad2C[4]; Vec3 pos; char pad3C[0x1C]; Link *link; } Obj;

static __inline__ void Scale3(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *d, float k)
{
    out->x = a->x + d->x * k;
    out->y = a->y + d->y * k;
    {
        float az = a->z;
        float dz = d->z * k;
        out->z = az + dz;
    }
}

static __inline__ void AddScaled2(Vec3 *out, const Vec3 *a, const Vec3 *d, float k)
{
    out->x = a->x + d->x * k;
    out->y = a->y + d->y * k;
    out->z = a->z + d->z * k;
}

void func_141690(Obj *o)
{
    Vec3 d;
    Seg *s = o->link->seg;

    Scale3(&d, &o->half, 0.375f);
    AddScaled(&s->a, &o->pos, &d, 1.0f);
    AddScaled2(&s->b, &o->pos, &d, -1.0f);
}
