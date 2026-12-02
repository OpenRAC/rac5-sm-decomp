/* USA LEVEL_17.REL 0x15DEA0, 792-byte body.
 * Measured pinned links 744 bytes with 189 differing words.
 * The first differing byte is at +0x0.
 * Recover the original vector-copy and normalization helpers and their storage lifetimes before retrying.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct State State;
typedef struct EffectProfile EffectProfile;

typedef struct {
    Vec4 basis[3];
    Vec4 position;
    char padding40[0x18];
    State *data;
    char padding5c[0x1b];
    unsigned char at77;
} Obj;

typedef struct {
    char padding00[0x24];
    unsigned int key;
    char padding28[0x1c];
} Resource;

typedef struct {
    char padding00[0x34];
    Resource *resources;
    unsigned int count;
} ResourceList;

extern ResourceList *D_001A7EA0;
extern char D_001C0100[];
extern unsigned int D_001C8520[];
extern Vec3 D_001C8540[];
extern EffectProfile D_001C8598;
extern void func_103A68(Vec3 *out, Obj *obj, Vec3 *local, unsigned int count);
extern Obj *func_06FE68(Resource *resource, unsigned int key, char *tag, int flags);
extern void func_17B930(Obj *obj, State *state, EffectProfile *profile,
                        Vec3 *direction, signed char slot);
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float lengthSquared);
extern float sinf(float angle);

static inline Resource *findResource(unsigned int key)
{
    unsigned int i;
    unsigned int count = D_001A7EA0->count;

    if (count) {
        Resource *resource = D_001A7EA0->resources;
        for (i = 0; i < count; ++i, ++resource) {
            if (resource->key == key)
                return resource;
        }
    }
    return 0;
}

void func_15DEA0(Obj *obj, unsigned char variant)
{
    Vec3 offsets[7];
    unsigned int i;

    func_103A68(offsets, obj, D_001C8540, 7);
    for (i = 0; i < 7; ++i) {
        Resource *resource = findResource(0x79ba7038U);
        Obj *spawn = 0;

        if (resource)
            spawn = func_06FE68(resource, D_001C8520[i], D_001C0100, 0xff);
        if (spawn) {
            Vec3 direction;
            float angle, scale, lengthSquared;

            spawn->basis[2] = obj->basis[2];
            spawn->basis[0] = obj->basis[0];
            spawn->basis[1] = obj->basis[1];
            spawn->position = obj->position;
            spawn->position.x += offsets[i].x;
            spawn->position.y += offsets[i].y;
            spawn->position.z += offsets[i].z;

            direction = offsets[i];
            angle = (float)rand() * 4.656612873077393e-10f * 0.2617993950843811f +
                    0.7853981852531433f;
            scale = cosf(angle);
            lengthSquared = direction.x * direction.x + direction.z * direction.z;
            if (!(lengthSquared < 2.384185791015625e-7f)) {
                scale /= sqrtf(lengthSquared);
                direction.x *= scale;
                direction.z *= scale;
            }
            direction.y = sinf(angle);
            func_17B930(spawn, spawn->data, &D_001C8598, &direction, -1);
            spawn->at77 = variant;
        }
    }
}
