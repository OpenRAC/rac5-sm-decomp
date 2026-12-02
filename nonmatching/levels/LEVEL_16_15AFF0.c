/* USA LEVEL_16.REL 0x15AFF0, 516-byte body.
 * Measured pinned links 492 bytes with 124 differing words.
 * The first differing byte is at +0x10.
 * Trace the source-level lifetimes of angle, radius and scale through the inlined resource lookup.
 */
typedef struct {
    float yMin, yMax, radius, scaleMin, scaleMax, interval;
} SpawnConfig;

typedef struct {
    char prefix[0x30];
    float position[3];
    char padding3c[0x18];
    SpawnConfig *config;
    char padding58[0x18];
    float timer;
} Obj;

typedef struct {
    char prefix[0x24];
    unsigned int key;
    char padding28[0x1c];
} Resource;

typedef struct {
    char prefix[0x34];
    Resource *resources;
    unsigned int count;
} ResourceList;

extern ResourceList *D_001B48A0;
extern char D_001CCC80[];
extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern Obj *func_06F830(Resource *resource, unsigned int key, char *tag, int flags);
extern void func_15ABF8(Obj *obj, float scale);

static inline float randomFraction(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline Resource *findResource(unsigned int key)
{
    unsigned int i;
    unsigned int count = D_001B48A0->count;

    if (count != 0) {
        Resource *resource = D_001B48A0->resources;
        for (i = 0; i < count; ++i, ++resource) {
            if (resource->key == key)
                return resource;
        }
    }
    return 0;
}

void func_15AFF0(Obj *controller)
{
    float timer = controller->timer - 1.0f;
    controller->timer = timer;
    if (timer <= 0.0f) {
        SpawnConfig *config = controller->config;
        float scale = config->scaleMin;
        float scaleRange = config->scaleMax - scale;
        float y, yRange, angle, radius;
        float position[3];
        Resource *resource;
        Obj *spawn = 0;

        scale += scaleRange * randomFraction();
        y = config->yMin;
        yRange = config->yMax - y;
        y += yRange * randomFraction();
        angle = (randomFraction() * 2.0f) * 3.1415927410125732f;
        position[0] = cosf(angle);
        position[2] = sinf(angle);
        radius = config->radius;
        radius *= randomFraction();
        position[1] = y;
        position[2] *= radius;
        position[0] *= radius;

        resource = findResource(0x52addbe4U);
        if (resource)
            spawn = func_06F830(resource, 0x52addbe4U, D_001CCC80, 0xff);
        if (spawn) {
            spawn->position[0] = position[0];
            spawn->position[1] = position[1];
            spawn->position[2] = position[2];
            func_15ABF8(spawn, scale);
        }
        controller->timer = config->interval;
    }
}
