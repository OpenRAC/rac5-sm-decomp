/* RAC5 role
 * Symbol: func_076338
 * Name: DrawStaticObjects
 * Kind: descriptive
 * Subsystem: Rendering / Static geometry
 * Confidence: high
 * Behavior: Sets the render state, then walks every group of static objects
 *   of the world. An object of an enabled category is tested with its scaled
 *   bounding sphere against the view; a visible one gets its lights and is
 *   drawn with the coarse model when it is farther than its own range from the
 *   eye, with the fine model otherwise. Fine objects whose sphere touches the
 *   point D_001978F8 are stored in a list of at most sixteen.
 * Evidence: func_06EC28 is the sphere test, func_077788 returns the mesh of
 *   a group id, func_0777B8 draws one object with a detail index and a layer
 *   mask, and D_001E2550 with its counter D_0019785C is the list that a
 *   neighbouring function submits in a second pass. The meaning of the point
 *   D_001978F8 is inferred from its use only.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x076338; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x076338 */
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
    char pad_00[0xC];
    float scale;
    char pad_10[0xD0];
    Vec3 center;
    float radius;
} Model;

typedef struct {
    char pad_00[0x1C];
    Model *model;
} Mesh;

typedef struct {
    float matrix[12];
    Vec3 position;
    char pad_3C[8];
    float scale;
    float range;
    char pad_4C[4];
    float extra;
    char pad_54[8];
    int light;
    unsigned char category;
    unsigned char flags;
    unsigned char lights;
    unsigned char layers;
    int extras[1];
} Object;

typedef struct {
    int unk_00;
    unsigned int id;
    char pad_08[8];
    Object *objects;
    unsigned int count;
} Group;

typedef struct {
    char pad_00[0x24];
    Group *groups;
    unsigned int count;
} World;

typedef struct {
    Object *object;
    Mesh *mesh;
    unsigned int layers;
    float scale;
} Near;

typedef struct {
    unsigned char on;
} Flag;

extern World *D_001A7EA0;
extern unsigned int D_0019785C;
extern Vec3 D_001978F8;
extern Near D_001E2550[];

extern void func_08F0C0(int a);
extern void func_08F240(int a, int b);
extern void func_08F248(int a, int b);
extern void func_08F250(int a, int b);
extern void func_08F260(float a, float b);
extern Mesh *func_077788(unsigned int id);
extern void func_103B00(float *out, float *matrix, float *in);
extern int func_06EC28(Sphere *sphere);
extern void func_07E950(int light);
extern int func_07EAF0(void *sphere, int mode, int count, void *extras);
extern void func_0777B8(Object *object, Mesh *mesh, unsigned int detail, unsigned int layers, unsigned int color,
                        unsigned int option, unsigned int mode, unsigned int flags, unsigned int buffer,
                        unsigned char alpha, unsigned char pass, unsigned int tint, unsigned int context,
                        unsigned short group, float factor);

static inline float Square(float x)
{
    return x * x;
}

static inline float LengthSquared(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

static inline unsigned char IsLess(float a, float b)
{
    Flag less;

    less.on = a < b;
    return less.on;
}

static inline void AddNear(Object *object, Mesh *mesh, unsigned int layers)
{
    if (D_0019785C < 16) {
        D_001E2550[D_0019785C].object = object;
        D_001E2550[D_0019785C].mesh = mesh;
        D_001E2550[D_0019785C].layers = layers;
        D_001E2550[D_0019785C].scale = 1.0f / (mesh->model->scale * 0.01f * object->scale);
        D_0019785C++;
    }
}

void func_076338(const Vec3 *eye, unsigned int categories)
{
    unsigned int i;
    unsigned int j;

    if (D_001A7EA0 == 0)
        return;
    D_0019785C = 0;
    func_08F0C0(5);
    func_08F0C0(9);
    func_08F240(1, 1);
    func_08F248(0, 1);
    func_08F250(0, 0);
    func_08F260(16.0f, 16.0f);
    func_08F0C0(1);
    for (i = 0; i < D_001A7EA0->count; i++) {
        Group *group = &D_001A7EA0->groups[i];
        unsigned int color = 0xFFFFFF;

        if (group->id != 0xFFFFFFFF) {
            Mesh *mesh = func_077788(group->id);
            Object *object = group->objects;
            Model *model = mesh->model;

            for (j = 0; j < group->count; j++) {
                if ((object->flags & 1) && ((1 << object->category) & categories)) {
                    Vec3 center;
                    Sphere sphere;
                    int visible;

                    center.x = model->center.x * 0.01f;
                    center.y = model->center.y * 0.01f;
                    center.z = model->center.z * 0.01f;
                    sphere.radius = model->radius * 0.01f * object->scale;
                    func_103B00(&sphere.center.x, object->matrix, &center.x);
                    visible = func_06EC28(&sphere);
                    if (visible) {
                        int context;
                        unsigned int layers;
                        unsigned int flags;

                        func_07E950(object->light);
                        context = func_07EAF0(&sphere, 1, object->lights, object->extras);
                        flags = object->flags;
                        layers = object->layers << ((flags & 0x30) >> 1);
                        if (LengthSquared(object->position.x - eye->x, object->position.y - eye->y, object->position.z - eye->z) >= Square(object->range * 3.0f + object->extra)) {
                            func_0777B8(object, mesh, 1, layers, color | 0xFF000000, 0, 1, (flags >> 2) & 1, visible, 0, 0, 0xFFCCAA00, context, 0, object->scale);
                        } else {
                            func_0777B8(object, mesh, 0, layers, color | 0xFF000000, 0, 1, (flags >> 2) & 1, visible, 0, 0, 0xFFCCAA00, context, 0, object->scale);
                            if (IsLess(LengthSquared(sphere.center.x - D_001978F8.x, sphere.center.y - D_001978F8.y, sphere.center.z - D_001978F8.z), Square(sphere.radius + 1.0f)))
                                AddNear(object, mesh, layers);
                        }
                    }
                }
                object = (Object *)((char *)object + (object->lights * 8 + 0x64));
            }
        }
    }
}
