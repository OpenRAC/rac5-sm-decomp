/*
 * USA LEVEL_01.REL 0x13D308 through 0x13D5FC (exclusive).
 * Pinned -O2 -G0 isolated link: 760 of 756 bytes by size,
 * 177 differing words, first differing word at +0x4.
 * Compare the first basis projection's aliasing with observed caller-owned
 * objects to explain the saved-register change before the contact branch.
 */
/* Builds a contact point and falls back to a fixed offset if the ray is blocked. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    unsigned char unused[0x30];
    Vec3 position;
} Origin;

typedef struct {
    unsigned char unused[0x0c];
    unsigned short flags;
    unsigned char gap_0e[0x52];
    Vec3 bias;
    unsigned char gap_6c[0x82];
    unsigned char slot;
} Contact;

typedef struct {
    Vec3 point;
    unsigned char rest[0x14];
} Hit;

extern const Vec3 D_0021B588[];
extern const Vec3 D_0021B5B8;
extern Vec4 D_00235140[4];

extern float sqrtf(float);
extern int func_020CE0(float, float *, Hit *, Vec3 *, Vec3 *, int, int, int);

static __inline__ void add_scaled(Vec3 *out, const Vec3 *base,
                                  const Vec3 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

static __inline__ float distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

void func_13D308(const Origin *origin, Contact *contact, Vec3 *point, float *range)
{
    Vec3 offset = D_0021B588[contact->slot];
    float hit_range = 100.0f;
    Hit hit;

    add_scaled(point, &D_00235140[3].xyz, &D_00235140[0].xyz, offset.x);
    add_scaled(point, point, &D_00235140[1].xyz, offset.y);
    add_scaled(point, point, &D_00235140[2].xyz, offset.z);
    point->x += contact->bias.x;
    point->z += contact->bias.z;
    *range = distance(point, &origin->position);
    contact->flags |= 8;
    func_020CE0(*range, &hit_range, &hit, point, &D_00235140[2].xyz, 0x68, 0, 0);
    contact->flags &= 0xfff7;
    if (hit_range < *range) {
        offset = D_0021B5B8;
        add_scaled(point, &D_00235140[3].xyz, &D_00235140[1].xyz, offset.y);
        add_scaled(point, point, &D_00235140[2].xyz, offset.z);
        *range = distance(point, &origin->position);
    }
}
