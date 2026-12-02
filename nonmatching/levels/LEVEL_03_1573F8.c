/* USA LEVEL_03.REL:1573F8. Moves configured objects along paths and runs their arrival and refresh callbacks.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_03.REL:1573F8: 1264/1388 linked bytes,
 * 336 differing words, first difference +0x0.
 * Reopen when the following can be tested. Verify the configured array
 * bounds and the two callback producers, then recover the original movement
 * and normalization helpers.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct Object Object;
typedef void (*Update)(Object *);

typedef struct {
    char pad00[0x28];
    Update refresh;
} Methods;

typedef struct {
    char pad00[0x10];
    Methods *methods;
} Class;

struct Object {
    Vec4 basis[3];
    Vec4 pos;
    Class *type;
    unsigned char id;
    unsigned char state;
    char pad46[0x0e];
    void *config;
    char pad58[0x0c];
    unsigned int flags;
};

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0x0c];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    char pad04[0x0c];
    int terrain;
    float speed;
    char pad18[8];
    Object *objects[12];
    Update finish[12];
    char pad80[8];
    unsigned char mode[12];
    unsigned char pointIndex[12];
    char padA0[4];
    unsigned char count;
} Config;

extern float sqrtf(float);
extern int func_084588(int handle, float *position);

static __inline__ float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len = LengthSquared(v);
    if (2.384185791015625e-7f <= len) {
        float inverse = 1.0f / sqrtf(len);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_1573F8(Object *owner, float step)
{
    Config *cfg = owner->config;
    unsigned int i;

    for (i = 0; i < cfg->count; ++i) {
        Object *object = cfg->objects[i];
        unsigned char mode = cfg->mode[i];
        if (mode == 2) {
            Vec3 *p, *z;
            Vec3 d;
            Vec4 *point;
            float len;
            Update callback;
            if (!cfg->path || owner->state != 2)
                continue;
            point = &cfg->path->points[cfg->pointIndex[i]];
            p = &object->pos.v;
            d.x = point->v.x - p->x;
            d.y = point->v.y - p->y;
            d.z = point->v.z - p->z;
            len = LengthSquared(&d);
            if (2.384185791015625e-7f <= len) {
                float factor = cfg->speed * step / sqrtf(len);
                p->x += factor * d.x;
                p->y += factor * d.y;
                p->z += factor * d.z;
            }
            if (LengthSquared(&d) <= 0.5f) {
                if (cfg->pointIndex[i] == cfg->path->count - 1) {
                    callback = cfg->finish[i];
                    if (!callback)
                        cfg->mode[i] = 4;
                    else {
                        callback(object);
                        owner->state = 0;
                    }
                    continue;
                }
                ++cfg->pointIndex[i];
            } else {
                d.x = point->v.x - p->x;
                d.y = point->v.y - p->y;
                d.z = point->v.z - p->z;
                Normalize(&d);
                z = &object->basis[2].v;
                z->x = (d.x - z->x) * 0.028f + z->x;
                z->y = (d.y - z->y) * 0.028f + z->y;
                z->z = (d.z - z->z) * 0.028f + z->z;
                Normalize(z);
                Cross(&object->basis[0].v, &object->basis[1].v, z);
                Cross(&object->basis[1].v, z, &object->basis[0].v);
            }
            callback = object->type->methods->refresh;
            if (callback)
                callback(object);
        } else if (mode == 4) {
            object->pos.v.y += -0.32666668f;
            if (func_084588(cfg->terrain, &object->pos.v.x)) {
                Config *live = owner->config;
                unsigned int index = i & 0xff;
                live->mode[index] = 1;
                live->objects[index]->flags |= 0x20;
                live->objects[index]->flags |= 0x10;
            }
        }
    }
}
