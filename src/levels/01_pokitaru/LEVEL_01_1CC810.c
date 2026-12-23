/* RAC5 role
 * Symbol: func_1CC810
 * Name: DrawCrateSet
 * Kind: descriptive
 * Subsystem: Rendering / Crates
 * Confidence: high
 * Behavior: Draws a crate set. It uploads an ambient and a tint color,
 *   rebuilds the lists of the set and stops when they are empty. For every
 *   listed crate it counts down the delay of its cached light packet and
 *   rebuilds that packet when needed, then draws the crates that are within
 *   the draw distance and in view with their color, position and scale, and
 *   adds up to 16 crates that lie fully inside the view to a table with their
 *   kind and id.
 * Evidence: func_1CC498 rebuilds the lists of the same set, func_07B428 is
 *   the accepted sphere test against the view, func_1CB9D8 builds a light
 *   packet and the three dlib_displist imports append to the display list.
 *   D_00240610 holds six planes. What reads the table at D_0023AC58 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1CC810; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1CC810 */
typedef unsigned int QW __attribute__((mode(TI)));

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    unsigned int w[4];
} Tag;

typedef struct {
    int w00;
    QW *cur;
    Tag *tag;
    char pad0C[0x18];
    char *scratch;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DoubleBuffer;

typedef struct {
    unsigned int color : 24;
    unsigned int crate : 8;
    Vec3 position;
} Part;

typedef struct {
    int w00;
    unsigned int size;
    void *data;
} Strip;

typedef struct {
    char pad00[0x10];
    float radius;
    Strip *strips;
    int w18;
    unsigned short strip_count;
    char pad1E[0xE];
    float scale;
    int w30;
    void *material;
    char pad38[0x78];
    Part *parts;
    unsigned int part_count;
    int wB8;
} Group;

typedef struct {
    int w00;
    int kind;
    char pad08[0x2C];
} Skin;

typedef struct {
    int w00;
    Skin *skins;
} Model;

typedef struct {
    char pad00[0x40];
    Model *model;
    unsigned char group;
    char pad45[0x2F];
    unsigned short id;
    char pad76[0xA];
} Crate;

typedef struct {
    char pad00[0xC];
    Crate *crates;
    char pad10[0x2C];
    unsigned char group_count;
} Info;

typedef struct {
    unsigned char delay;
    unsigned char light;
    unsigned char mode;
    char pad03;
    void *packet;
} LightCache;

typedef struct {
    float distance;
    unsigned char flag;
} Options;

typedef struct {
    Options *options;
    Info *info;
    Group *groups;
    LightCache *cache;
} CrateSet;

typedef struct {
    Crate *crate;
    int kind;
    unsigned int key;
} Visible;

typedef struct RenderContext RenderContext;

extern DoubleBuffer db_dlist;
extern Tag g_cntTag;
extern Vec4 D_0022A430;
extern unsigned int D_001F63D4;
extern unsigned int D_001F63D0;
extern unsigned int D_001EF418;
extern unsigned char D_001F689C;
extern unsigned int D_001F6168;
extern Visible D_0023AC58[16];
extern Vec4 D_00240610[6];

extern void *memset(void *p, int c, unsigned int n);
extern void dlib_displist_qw(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void dlib_displist_add_call(DisplayList *list, void *packet) __asm__("dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata");
extern void dlib_displist_add_ref(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern void func_1CC498(CrateSet *set);
extern void func_08F030(void);
extern void func_0A0928(int feature);
extern void func_0A0908(int feature);
extern void func_093EA8(int state);
extern void func_0A0BC0(int a0);
extern void func_0A0A20(unsigned int color);
extern void func_0A0A70(int a0);
extern void func_0A0A10(int a0);
extern void func_0A0AA0(float u, float v);
extern void func_0A0B78(float u, float v);
extern char *func_099328(unsigned int slot, int alternate);
extern int func_0941B0(void *material, unsigned int index, unsigned int frame, int upload);
extern int func_07B428(Vec3 *center, float radius);
extern char *func_1CB9D8(void *packet, unsigned int *light, CrateSet *set, Group *group, Crate *crate, Vec3 *position, int mode);
extern void func_08CD00(unsigned int color);
extern void func_08CF40(Vec3 *position, int mode, int a2, int a3);
extern int func_0A1D08(int program);
extern void func_0A1C30(void);

static inline void Unpack(DisplayList *list, unsigned int command, const Vec4 *value)
{
    *list->tag = g_cntTag;
    list->cur[0] = 0;
    ((unsigned int *)list->cur)[3] = command;
    list->cur[1] = *(QW *)value;
    *(unsigned short *)list->tag = 2;
    list->tag = (Tag *)(list->cur + 2);
    list->cur += 3;
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline unsigned char IsInside(const Vec3 *point, float limit)
{
    float x = point->x;
    float y = point->y;
    float z = point->z;
    Vec4 *plane = D_00240610;

    do {
        if (x * plane->x + y * plane->y + z * plane->z + plane->w < limit)
            return 0;
        plane++;
    } while (plane != D_00240610 + 6);
    return 1;
}

static inline unsigned int CountParts(const Group *group, unsigned int groups)
{
    const Group *end = group + groups;
    unsigned int count = 0;

    for (; group != end; group++)
        count += group->part_count;
    return count;
}

static inline void AddVisible(Crate *crate)
{
    if (D_001F6168 != 16) {
        Visible *entry = &D_0023AC58[D_001F6168];

        entry->crate = crate;
        entry->kind = crate->model->skins[crate->group].kind;
        entry->key = ~crate->id;
        D_001F6168++;
    }
}

void func_1CC810(CrateSet *set)
{
    DoubleBuffer *lists = &db_dlist;
    DisplayList *list = lists->list;
    Vec4 ambient = { 0.0f, 0.0f, 0.0f, 1.0f };
    Vec4 tint = D_0022A430;
    Info *info;
    LightCache *cache;
    Vec3 *eye;
    Crate *crates;
    Group *group;
    Group *end;
    float range;

    Unpack(list, 0x6C01001C, &ambient);
    Unpack(list, 0x6C01001D, &tint);
    D_001F63D4 = 0xFFFFFFFF;
    D_001F63D0 = 0xFF;
    func_1CC498(set);
    info = set->info;
    if (CountParts(set->groups, info->group_count) == 0)
        return;
    func_08F030();
    func_0A0928(4);
    func_0A0908(5);
    func_0A0908(1);
    func_093EA8(0);
    func_0A0BC0(0);
    func_0A0A20(0xFFFFFFFF);
    func_0A0A70(0);
    func_0A0A10(1);
    func_0A0AA0(1.0f, 1.0f);
    func_0A0B78(0.0f, 0.0f);
    func_0A0928(14);
    cache = set->cache;
    range = set->options->distance * set->options->distance;
    eye = (Vec3 *)(func_099328(D_001EF418, 0) + 0x70);
    D_001F689C = set->options->flag;
    crates = set->info->crates;
    for (group = set->groups, end = group + info->group_count; group != end; group++) {
        if (group->part_count != 0) {
            Strip *strips;
            Strip *strips_end;
            Part *part;
            Part *parts_end;
            float radius;

            func_0941B0(group->material, 0, 0, 0);
            strips = group->strips;
            strips_end = strips + group->strip_count;
            part = group->parts;
            parts_end = part + group->part_count;
            radius = group->radius;
            do {
                int near = DistanceSquared(eye, &part->position) < range;
                int visibility = 0;
                unsigned int index;
                LightCache *entry;
                unsigned int light;
                unsigned int delay;

                if (near)
                    visibility = func_07B428(&part->position, radius);
                index = part->crate;
                entry = &cache[index];
                light = 0;
                delay = entry->delay;
                if (delay != 0) {
                    Crate *crate;

                    delay--;
                    entry->delay = delay;
                    crate = &crates[index];
                    if (delay != 0) {
                        if (near) {
                            char *packet = lists->list->scratch - 0xA0;

                            lists->list->scratch = packet;
                            func_1CB9D8(packet, &light, set, group, crate, &part->position, 3);
                            dlib_displist_add_call(lists->list, packet);
                        }
                    } else {
                        void *packet = entry->packet;

                        func_1CB9D8(packet, &light, set, group, crate, &part->position, entry->mode);
                        entry->light = light;
                        if (visibility)
                            dlib_displist_add_call(lists->list, packet);
                    }
                } else {
                    if (visibility)
                        dlib_displist_add_call(lists->list, entry->packet);
                    light = entry->light;
                }
                if (visibility) {
                    Strip *strip;
                    float size;
                    Vec4 scale;
                    Vec4 *vector;

                    func_08CD00(part->color | 0xFF000000);
                    func_08CF40(&part->position, 2, 0, 0);
                    if (visibility == 3)
                        func_0A1D08(0x14);
                    else
                        func_0A1D08(0x11);
                    size = 1.0f / group->scale;
                    vector = &scale;
                    memset(vector, 0, sizeof(scale));
                    scale.w = 1.0f;
                    scale.x = size;
                    scale.y = size;
                    scale.z = size;
                    dlib_displist_qw(lists->list, 0, vector, 1);
                    func_0A1C30();
                    strip = strips;
                    do {
                        dlib_displist_add_ref(lists->list, strip->data, strip->size >> 4);
                        strip++;
                    } while (strip != strips_end);
                    if (IsInside(&part->position, -radius))
                        AddVisible(&crates[index]);
                }
                part++;
            } while (part != parts_end);
        }
    }
    D_001F689C = 0;
    func_0A0908(4);
    func_0A0928(10);
}
