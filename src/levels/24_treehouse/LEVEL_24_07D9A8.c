/* RAC5 role
 * Symbol: func_07D9A8
 * Name: DrawStaticObjects
 * Kind: descriptive
 * Subsystem: Rendering / Static geometry
 * Confidence: high
 * Behavior: Sets the render state, then walks every group of static objects
 *   of the world. An object of an enabled category is tested with its scaled
 *   bounding sphere against the view; a visible one gets its lights and is
 *   drawn with the coarse model when it is farther than its own range from the
 *   eye, with the fine model otherwise. Fine objects whose sphere touches the
 *   point D_001C6F48 are stored in a list of at most sixteen.
 * Evidence: func_075B58 is the sphere test, func_07E530 returns the mesh of
 *   a group id, func_07E560 draws one object with a detail index and a layer
 *   mask, and D_00206CC0 with its counter D_001C6EAC is the list that a
 *   neighbouring function submits in a second pass. The meaning of the point
 *   D_001C6F48 is inferred from its use only.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x07D9A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x07D9A8 */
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

extern World *D_001D7A10;
extern unsigned int D_001C6EAC;
extern Vec3 D_001C6F48;
extern Near D_00206CC0[];

extern void func_09A188(int a);
extern void func_09A2F8(int a, int b);
extern void func_09A300(int a, int b);
extern void func_09A308(int a, int b);
extern void func_09A318(float a, float b);
extern Mesh *func_07E530(unsigned int id);
extern void func_11BA10(float *out, float *matrix, float *in);
extern int func_075B58(Sphere *sphere);
extern void func_085D40(int light);
extern int func_085EE0(void *sphere, int mode, int count, void *extras);
extern void func_07E560(Object *object, Mesh *mesh, unsigned int detail, unsigned int layers, unsigned int color,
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
    if (D_001C6EAC < 16) {
        D_00206CC0[D_001C6EAC].object = object;
        D_00206CC0[D_001C6EAC].mesh = mesh;
        D_00206CC0[D_001C6EAC].layers = layers;
        D_00206CC0[D_001C6EAC].scale = 1.0f / (mesh->model->scale * 0.01f * object->scale);
        D_001C6EAC++;
    }
}

void func_07D9A8(const Vec3 *eye, unsigned int categories)
{
    unsigned int i;
    unsigned int j;

    if (D_001D7A10 == 0)
        return;
    D_001C6EAC = 0;
    func_09A188(5);
    func_09A188(9);
    func_09A2F8(1, 1);
    func_09A300(0, 1);
    func_09A308(0, 0);
    func_09A318(16.0f, 16.0f);
    func_09A188(1);
    for (i = 0; i < D_001D7A10->count; i++) {
        Group *group = &D_001D7A10->groups[i];
        unsigned int color = 0xFFFFFF;

        if (group->id != 0xFFFFFFFF) {
            Mesh *mesh = func_07E530(group->id);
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
                    func_11BA10(&sphere.center.x, object->matrix, &center.x);
                    visible = func_075B58(&sphere);
                    if (visible) {
                        int context;
                        unsigned int layers;
                        unsigned int flags;

                        func_085D40(object->light);
                        context = func_085EE0(&sphere, 1, object->lights, object->extras);
                        flags = object->flags;
                        layers = object->layers << ((flags & 0x30) >> 1);
                        if (LengthSquared(object->position.x - eye->x, object->position.y - eye->y, object->position.z - eye->z) >= Square(object->range * 3.0f + object->extra)) {
                            func_07E560(object, mesh, 1, layers, color | 0xFF000000, 0, 1, (flags >> 2) & 1, visible, 0, 0, 0xFFCCAA00, context, 0, object->scale);
                        } else {
                            func_07E560(object, mesh, 0, layers, color | 0xFF000000, 0, 1, (flags >> 2) & 1, visible, 0, 0, 0xFFCCAA00, context, 0, object->scale);
                            if (IsLess(LengthSquared(sphere.center.x - D_001C6F48.x, sphere.center.y - D_001C6F48.y, sphere.center.z - D_001C6F48.z), Square(sphere.radius + 1.0f)))
                                AddNear(object, mesh, layers);
                        }
                    }
                }
                object = (Object *)((char *)object + (object->lights * 8 + 0x64));
            }
        }
    }
}
