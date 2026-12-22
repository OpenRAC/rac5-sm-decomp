/* RAC5 role
 * Symbol: func_165188
 * Name: DrawPathedLightweights
 * Kind: descriptive
 * Subsystem: Lightweight models / Batch drawing
 * Confidence: high
 * Behavior: Queues and draws the visible items of a lightweight model. It
 *   takes the free part of the shared instance batch, walks every item of
 *   every group, refreshes the cached visibility of the item object once per
 *   frame, builds the item transform, tests the scaled bounding sphere against
 *   the view volume and fills one 0x90 byte instance with the inverse length
 *   of the third axis. The inner walk ends early when the batch is full. The
 *   batch cursor advances by the number of queued instances, which are then
 *   drawn with one call.
 * Evidence: Lies between the callbacks of FlyingCarLightweightPathed and is
 *   reached through a function pointer at 0x221B54. func_072680 and
 *   func_072700 are view volume tests, func_02E058 fills an instance and
 *   func_02EF60 draws the batch; both belong to the lightweight model code.
 *   The batch cursor and limit are fields 0x1A9C and 0x1AA0 of D_00200578.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x165188; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x165188 */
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
    int frame;
    int visible;
    int pad_08;
    Sphere sphere;
} Visibility;

typedef struct {
    char pad_00[0x58];
    Visibility *visibility;
} Object;

typedef struct {
    Object *object;
    char pad_04[0x24];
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

extern Batch D_00200578;
extern int D_001C73B8;

extern float sqrtf(float x);
extern void func_02D870(Preset *preset, unsigned int first, unsigned int second, unsigned char state);
extern int func_072680(Sphere *sphere);
extern float func_165648(Item *item, Transform *transform, int mode);
extern int func_072700(Sphere *sphere);
extern void func_02E058(Instance *instance, Material *material, Transform *transform, Vec3 *position, unsigned int color, int planes, float inverse_scale);
extern void func_02EF60(int mode, Instance *instances, int count, Material *material, Preset *preset, int index, int extra);

static __inline__ int IsVisible(Visibility *visibility)
{
    if (visibility->frame != D_001C73B8) {
        visibility->frame = D_001C73B8;
        visibility->visible = func_072680(&visibility->sphere);
    }
    return visibility->visible;
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ Instance *Advance(Instance *instance, int count)
{
    return instance + count;
}

void func_165188(Model *model)
{
    Preset preset;
    Transform transform;
    Sphere sphere;
    Material *material = &model->material;
    Instance *first = D_00200578.cursor;
    int room = D_00200578.limit - first;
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
        func_02D870(&preset, 0xFFFFFFFF, 0xFFFFFFFF, 1);
        for (group = model->groups; group != 0; group = group->next) {
            item = group->items;
            end = item + group->count;
            for (; item != end; item++) {
                if (IsVisible(item->object->visibility)) {
                    radius = model->material.scale * func_165648(item, &transform, 0);
                    Copy3(&sphere.center, &transform.position);
                    sphere.radius = radius;
                    planes = func_072700(&sphere);
                    if (planes != 0) {
                        inverse = 1.0f / Length(&transform.axis[2]);
                        func_02E058(instance, material, &transform, &transform.position, 0xFFFFFFFF, planes, inverse);
                        instance++;
                        if (instance == limit)
                            break;
                    }
                }
            }
        }
        count = instance - first;
        D_00200578.cursor += count;
        if (count > 0)
            func_02EF60(0, first, count, material, &preset, 0, 0);
    }
}
