/* RAC5 role
 * Symbol: func_111698
 * Name: QueueVisibleElements
 * Kind: descriptive
 * Subsystem: Rendering / Draw queue
 * Confidence: medium
 * Behavior: Takes the free part of a shared item pool and walks the groups
 *   of the drawer and the elements of each group. Each element is tested as a
 *   sphere against five view planes with ten times its radius to reject it and
 *   2.5 times its radius to clear the visible bit, and the result is stored in
 *   the element. For a visible element it builds a scaled transform and fills
 *   one draw item until the pool is full. At the end it advances the pool and
 *   submits the queued items.
 * Evidence: func_0ECD00 scales a transform, func_029CF8 fills an item and
 *   func_02AC00 walks the submitted items. When the pool is full the walk
 *   still goes on with the next group. What the result of func_060200 selects
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x111698, LEVEL_21.REL + 0x111698; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x111698 */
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
    char pad_04[0xD8];
    Vec3 transform[3];
    Vec3 center;
    char pad_10C;
    unsigned char visible;
    char pad_10E[0x136];
    float radius;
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
    int callbacks[6];
    char model[0x2C];
    float scale;
} Drawer;

typedef struct Item {
    char pad_00[0x90];
} Item;

typedef struct ItemPool {
    char pad_00[0x1A9C];
    Item *cur;
    Item *end;
} ItemPool;

typedef struct Placement {
    Vec3 row0;
    Vec3 row1;
    Vec3 row2;
    Vec3 row3;
} Placement;

extern ItemPool D_0017B278;
extern int *D_0015B710;
extern Frustum *D_0014ADC0;

extern float sqrtf(float x);
extern void func_0ECD00(Placement *out, void *a1, Vec3 *transform, float x, float y, float z);
extern int func_060200(Vec3 *center, float radius);
extern void func_029CF8(Item *item, void *a1, void *a2, void *a3, int a4, int a5, float f);
extern void func_02AC00(int a0, int items, int count, char *a3, int *a4, int a5, int a6);

static __inline__ float Length3(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ int Classify(Frustum *frustum, Vec3 *center, float near, float far)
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

void func_111698(Drawer *o)
{
    Placement place;
    Item *first;
    Item *cur;
    Item *last;
    Group *group;
    Elem *e;
    char *model;
    int *callbacks;
    float radius;
    float scale;
    float inv;
    int handle;
    int flags;
    int kind;
    int count;

    model = o->model;
    callbacks = o->callbacks;
    first = D_0017B278.cur;
    last = first + (D_0017B278.end - first);
    cur = first;
    handle = *D_0015B710;
    scale = o->scale;
    if (first < last) {
        for (group = o->groups; group != 0; group = group->next) {
            for (e = *group->head; e != 0; e = e->next) {
                radius = e->radius * 2.5f;
                flags = Classify(D_0014ADC0, &e->center, -radius, -(e->radius * 10.0f));
                e->visible = flags;
                if (flags & 1) {
                    func_0ECD00(&place, 0, e->transform, scale, scale, scale);
                    inv = 1.0f / Length3(&place.row2);
                    kind = func_060200(&e->center, radius);
                    func_029CF8(cur, model, &place, &place.row3, handle, kind, inv);
                    cur++;
                    if (cur == last)
                        break;
                }
            }
        }
        count = cur - first;
        D_0017B278.cur += count;
        if (count > 0)
            func_02AC00(0, (int)first, count, model, callbacks, 0, 0);
    }
}
