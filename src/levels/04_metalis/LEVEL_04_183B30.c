/* RAC5 role
 * Symbol: func_183B30
 * Name: DrawVisibleParticles
 * Kind: descriptive
 * Subsystem: Rendering / Particle models
 * Confidence: high
 * Behavior: Walks the groups of a particle model and adds one instance per
 *   visible item to the shared draw batch. The owner object is tested once per
 *   frame against the view with a sphere of its configured radius plus margin
 *   and the result is cached; each item is then tested with its own sphere.
 *   The batch cursor is advanced and the instances are drawn when at least one
 *   was added.
 * Evidence: The frame number D_0020D138 guards the cached flag, func_07E820
 *   and func_07E8D8 are the accepted sphere tests against the view planes,
 *   func_035EC8 fills one 144-byte instance and func_036DD0 draws the range
 *   from the cursor of D_0024D908.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x183B30; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x183B30 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    char pad_00[4];
    float radius;
    char pad_08[5];
    unsigned char margin;
} Config;

typedef struct {
    char pad_00[4];
    int frame;
    int visible;
} Visibility;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x18];
    Config *config;
    Visibility *visibility;
} Object;

typedef struct {
    Object *object;
    char pad_04[0x18];
} Item;

typedef struct Group Group;

struct Group {
    Group *next;
    char pad_04[8];
    Item *items;
    int count;
};

typedef struct {
    char pad_00[0x10];
    float scale;
} Material;

typedef struct {
    char pad_00[8];
    Group *groups;
    char pad_0C[0x10];
    Material material;
} Model;

typedef struct {
    char pad_00[0x90];
} Instance;

typedef struct {
    char pad_00[0x1A9C];
    Instance *cursor;
    Instance *limit;
} Batch;

typedef struct {
    int words[8];
} Preset;

extern Batch D_0024D908;
extern int D_0020D138;

extern float sqrtf(float x);
extern void func_0356E0(Preset *preset, unsigned int first, unsigned int second, unsigned char state);
extern int func_07E820(Sphere *sphere);
extern float func_184000(Item *item, Transform *transform);
extern int func_07E8D8(Sphere *sphere);
extern void func_035EC8(Instance *instance, Material *material, Transform *transform, Vec3 *position, unsigned int color, int planes, float inverse_scale);
extern void func_036DD0(int mode, Instance *instances, int count, Material *material, Preset *preset, int index, int extra);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ int IsVisible(Item *item)
{
    Config *config;
    Visibility *visibility;
    Sphere sphere;

    config = item->object->config;
    visibility = item->object->visibility;
    if (visibility->frame != D_0020D138) {
        visibility->frame = D_0020D138;
        Copy3(&sphere.center, &item->object->position);
        sphere.radius = config->radius + config->margin;
        visibility->visible = func_07E820(&sphere);
    }
    return visibility->visible;
}

static __inline__ int Classify(Vec3 *center, float radius)
{
    Sphere sphere;

    Copy3(&sphere.center, center);
    sphere.radius = radius;
    return func_07E8D8(&sphere);
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ Instance *Advance(Instance *instance, int count)
{
    return instance + count;
}

void func_183B30(Model *model)
{
    Preset preset;
    Transform transform;
    Material *material = &model->material;
    Instance *first = D_0024D908.cursor;
    int room = D_0024D908.limit - first;
    Instance *limit = first + room;
    Instance *instance = first;
    Group *group;
    Item *item;
    Item *end;
    int planes;
    int count;
    float radius;
    float inverse;

    if (first < limit) {
        func_0356E0(&preset, 0xFFFFFFFF, 0xFFFFFFFF, 1);
        for (group = model->groups; group != 0; group = group->next) {
            item = group->items;
            end = item + group->count;
            for (; item != end; item++) {
                if (IsVisible(item)) {
                    radius = model->material.scale * func_184000(item, &transform);
                    planes = Classify(&transform.position, radius);
                    if (planes != 0) {
                        inverse = 1.0f / Length(&transform.axis[2]);
                        func_035EC8(instance, material, &transform, &transform.position, 0xFFFFFFFF, planes, inverse);
                        instance++;
                        if (instance == limit)
                            break;
                    }
                }
            }
        }
        count = instance - first;
        D_0024D908.cursor += count;
        if (count > 0)
            func_036DD0(0, first, count, material, &preset, 0, 0);
    }
}
