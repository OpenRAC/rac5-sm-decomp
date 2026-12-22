/* RAC5 role
 * Symbol: func_075BD0
 * Name: DrawStaticObjects
 * Kind: descriptive
 * Subsystem: Rendering / Static geometry
 * Confidence: high
 * Behavior: Sets the render state, then walks every group of static objects
 *   of the world. An object of an enabled category is tested with its scaled
 *   bounding sphere against the view; a visible one gets its lights and is
 *   drawn with the coarse model when it is farther than its own range from the
 *   eye, with the fine model otherwise. Fine objects whose sphere touches the
 *   point D_001A42F8 are stored in a list of at most sixteen.
 * Evidence: func_06E5F0 is the sphere test, func_076D10 returns the mesh of
 *   a group id, func_076D40 draws one object with a detail index and a layer
 *   mask, and D_001F1250 with its counter D_001A425C is the list that a
 *   neighbouring function submits in a second pass. The meaning of the point
 *   D_001A42F8 is inferred from its use only.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x075BD0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x075BD0 */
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

extern World *D_001B48A0;
extern unsigned int D_001A425C;
extern Vec3 D_001A42F8;
extern Near D_001F1250[];

extern void func_08FBC8(int a);
extern void func_08FD48(int a, int b);
extern void func_08FD50(int a, int b);
extern void func_08FD58(int a, int b);
extern void func_08FD68(float a, float b);
extern Mesh *func_076D10(unsigned int id);
extern void func_1044F0(float *out, float *matrix, float *in);
extern int func_06E5F0(Sphere *sphere);
extern void func_07DF10(int light);
extern int func_07E0B0(void *sphere, int mode, int count, void *extras);
extern void func_076D40(Object *object, Mesh *mesh, unsigned int detail, unsigned int layers, unsigned int color,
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
    if (D_001A425C < 16) {
        D_001F1250[D_001A425C].object = object;
        D_001F1250[D_001A425C].mesh = mesh;
        D_001F1250[D_001A425C].layers = layers;
        D_001F1250[D_001A425C].scale = 1.0f / (mesh->model->scale * 0.01f * object->scale);
        D_001A425C++;
    }
}

void func_075BD0(const Vec3 *eye, unsigned int categories)
{
    unsigned int i;
    unsigned int j;

    if (D_001B48A0 == 0)
        return;
    D_001A425C = 0;
    func_08FBC8(5);
    func_08FBC8(9);
    func_08FD48(1, 1);
    func_08FD50(0, 1);
    func_08FD58(0, 0);
    func_08FD68(16.0f, 16.0f);
    func_08FBC8(1);
    for (i = 0; i < D_001B48A0->count; i++) {
        Group *group = &D_001B48A0->groups[i];
        unsigned int color = 0xFFFFFF;

        if (group->id != 0xFFFFFFFF) {
            Mesh *mesh = func_076D10(group->id);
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
                    func_1044F0(&sphere.center.x, object->matrix, &center.x);
                    visible = func_06E5F0(&sphere);
                    if (visible) {
                        int context;
                        unsigned int layers;
                        unsigned int flags;

                        func_07DF10(object->light);
                        context = func_07E0B0(&sphere, 1, object->lights, object->extras);
                        flags = object->flags;
                        layers = object->layers << ((flags & 0x30) >> 1);
                        if (LengthSquared(object->position.x - eye->x, object->position.y - eye->y, object->position.z - eye->z) >= Square(object->range * 3.0f + object->extra)) {
                            func_076D40(object, mesh, 1, layers, color | 0xFF000000, 0, 1, (flags >> 2) & 1, visible, 0, 0, 0xFFCCAA00, context, 0, object->scale);
                        } else {
                            func_076D40(object, mesh, 0, layers, color | 0xFF000000, 0, 1, (flags >> 2) & 1, visible, 0, 0, 0xFFCCAA00, context, 0, object->scale);
                            if (IsLess(LengthSquared(sphere.center.x - D_001A42F8.x, sphere.center.y - D_001A42F8.y, sphere.center.z - D_001A42F8.z), Square(sphere.radius + 1.0f)))
                                AddNear(object, mesh, layers);
                        }
                    }
                }
                object = (Object *)((char *)object + (object->lights * 8 + 0x64));
            }
        }
    }
}
