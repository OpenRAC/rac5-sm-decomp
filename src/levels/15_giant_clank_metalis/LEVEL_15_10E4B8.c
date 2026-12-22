/* RAC5 role
 * Symbol: func_10E4B8
 * Name: DrawVisibleElements
 * Kind: descriptive
 * Subsystem: Rendering / Draw queue
 * Confidence: high
 * Behavior: Opens a model, then walks every group and every element of a
 *   drawer. Each element is tested as a sphere against five view planes and
 *   the result is stored in it; a visible element takes a 0x90-byte item from
 *   the shared pool, gets a colour mixed from the scene colour by its shade
 *   value, and is drawn at once. The model is closed at the end.
 * Evidence: func_029CF8 fills an item from a transform and a position,
 *   func_02AF10 submits one item, and func_02ACC8 and func_02AEC8 bracket the
 *   walk. The meaning of the result of func_060200 is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10E4B8, LEVEL_21.REL + 0x10E4B8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10E4B8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Elem {
    struct Elem *next;
    char pad_04[6];
    unsigned char visible;
    char pad_0B[0xB5];
    Vec3 center;
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    char pad_FC[0x134];
    float radius;
    char pad_234[0xC];
    float shade;
    char pad_244[0x98];
    int handle;
} Elem;

typedef struct Group {
    struct Group *next;
    char pad_04[8];
    Elem **head;
} Group;

typedef struct Frustum {
    char pad_00[0x60];
    Vec4 planes[5];
} Frustum;

typedef struct Drawer {
    char pad_00[8];
    Group *groups;
    char pad_0C[0x10];
    char callbacks[0x18];
    char model[0x2C];
} Drawer;

typedef struct Item {
    char pad_00[0x90];
} Item;

typedef struct ItemPool {
    char pad_00[0x1A9C];
    Item *cur;
    Item *end;
} ItemPool;

extern ItemPool D_0017B278;
extern unsigned int *D_0015B710;
extern Frustum *D_0014ADC0;

extern float sqrtf(float x);
extern void func_02ACC8(void *model, void *callbacks);
extern int func_060200(Vec3 *center, float radius);
extern void func_029CF8(Item *item, void *model, void *transform, void *position, int color, int kind, float scale);
extern void func_02AF10(Item *item, int count, void *model, void *callbacks, int handle, int flags);
extern void func_02AEC8(void *model, char *callbacks);

static inline int Classify(Frustum *frustum, Vec3 *center, float near, float far)
{
    float x = center->x;
    float y = center->y;
    float z = center->z;
    int flags;
    Vec4 *plane;
    Vec4 *end;
    float d;

    flags = 3;
    plane = frustum->planes;
    end = plane + 5;
    do {
        d = x * plane->x + y * plane->y + z * plane->z + plane->w;
        if (d < far)
            return 0;
        if (d < near)
            flags &= ~1;
        plane++;
    } while (plane != end);
    return flags;
}

static inline unsigned int Pack(int r, int g, int b)
{
    return 0xFF000000 | (b << 16) | (g << 8) | r;
}

void func_10E4B8(Drawer *o)
{
    unsigned int color = *D_0015B710;
    float red = (float)((int)(color & 0xFF) - 0xFF);
    float green = (float)((color >> 8) & 0xFF);
    float blue = (float)((color >> 16) & 0xFF);
    Group *group;
    Elem *e;
    Item *item;
    float radius;
    float scale;
    int flags;
    int kind;
    int tint;

    func_02ACC8(o->model, o->callbacks);
    for (group = o->groups; group != 0; group = group->next) {
        for (e = *group->head; e != 0; e = e->next) {
            radius = e->radius * 4.5f;
            flags = Classify(D_0014ADC0, &e->center, -radius, -(e->radius * 10.0f));
            e->visible = flags;
            if (flags & 1) {
                tint = Pack((int)(red * e->shade + 255.0f), (int)(green * e->shade), (int)(blue * e->shade));
                item = D_0017B278.cur++;
                scale = 1.0f / sqrtf(e->forward.x * e->forward.x + e->forward.y * e->forward.y + e->forward.z * e->forward.z);
                kind = func_060200(&e->center, radius);
                func_029CF8(item, o->model, &e->right, &e->position, tint, kind, scale);
                func_02AF10(item, 1, o->model, o->callbacks, e->handle, 0);
            }
        }
    }
    func_02AEC8(o->model, o->callbacks);
}
