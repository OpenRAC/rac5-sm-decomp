/* USA LEVEL_10.REL [0x15F778, 0x15F9EC).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 624/628 linked bytes, 155 differing words,
 * first differing word +0x4.
 *
 * Retry: Resolve the lifetimes across the sound and progress update before retrying scheduling.
 */

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    char pad00[0xC];
    void *collision;
    void *shape;
    void *material;
    char pad18[0x1C];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
    char pad08[0x37];
    unsigned char kind;
} Template;

typedef struct Object Object;

typedef struct Proxy Proxy;
typedef struct Voice Voice;

struct Proxy {
    Proxy *next;
    char pad04[0x0B];
    unsigned char far;
    Object *owner;
    Proxy **backLink;
};

struct Object {
    char pad00[0x30];
    Point position;
    char pad3C[4];
    Template *template;
    unsigned char model;
    unsigned char mode;
    char pad46[0x0E];
    Object **links;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float progress;
};

typedef struct {
    char pad00[0x334];
    Object *object;
    char pad338[8];
    float tilt;
} Controller;

typedef struct {
    char pad00[0x14];
    float sound[4];
} Sound;

extern Controller D_0023E540;
extern Sound *D_00210294;
extern char D_00238AF8[][0x68];
extern void func_081000(Object *obj, int sound, Voice **handle, int loop, int c4,
                        int b1, unsigned char priority, int b0,
                        float p0, float p1, float p2, float p3);
extern void func_1C9018(char *obj);
extern int func_0823F0(void *low, void *high, void *obj);
extern void func_0958E0(void *pool, void *proxy, Point *low, Point *high, unsigned int flags);

static __inline__ void removeProxy(Proxy *proxy)
{
    if (proxy->backLink != 0) {
        *proxy->backLink = proxy->next;
        if (proxy->next != 0)
            proxy->next->backLink = proxy->backLink;
        proxy->backLink = 0;
    }
}

void func_15F778(Object *obj)
{
    Sound *sound;
    Proxy *proxy;
    Model *model;
    Point low;
    Point high;
    unsigned int base;
    unsigned int flags;
    float progress;
    float height;
    int far;

    switch (obj->mode) {
    case 0:
        if (D_0023E540.object == obj &&
            (unsigned char)(__builtin_fabsf(D_0023E540.tilt) <= 0.1f)) {
            sound = D_00210294;
            if (sound)
                func_081000(obj, (int)sound, 0, 0, 0, 0, 0, 1,
                            sound->sound[0], sound->sound[1], sound->sound[2], sound->sound[3]);
            obj->mode = 1;
            func_1C9018((char *)obj->links[0]);
        }
        break;
    case 1:
        progress = obj->progress + 0.033333335f;
        height = obj->position.y - 0.033333335f;
        obj->progress = progress;
        obj->position.y = height;
        if (1.0f <= progress) {
            obj->mode = 2;
            obj->position.y = height + (progress - 1.0f);
        }
        proxy = obj->proxy;
        base = obj->flags & 0x1420;
        model = &obj->template->models[obj->model];
        flags = model->collision ? base | 0x81 : base | 1;
        if (model->shape)
            flags |= 0x100;
        if (model->material)
            flags |= 0x200;
        if (obj->template->kind == 1)
            flags |= 0x800;
        if (obj->flags & 8)
            flags |= 0x400;
        if (func_0823F0(&low, &high, proxy->owner)) {
            far = 8.0f < high.x - low.x || 8.0f < high.z - low.z;
            removeProxy(proxy);
            proxy->far = far;
            func_0958E0(D_00238AF8[far], proxy, &low, &high, flags);
        } else {
            removeProxy(proxy);
        }
        break;
    }
}
