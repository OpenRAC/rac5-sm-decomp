/* USA LEVEL_01.REL at 0x1CC810. Crate rendering callback.
 * gnu-ee-trial-divpad GNU EE and SN link yields 1700 of 1716 bytes.
 * 362 differing words. First difference at +0x8.
 * The default pinned route links 1692 bytes with the same first difference.
 * Reopen with a measured form of the two zero quadword stores and packet cursor writes. Review multiplayer prepass behavior and each placement’s local bindings first.
 */

typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

typedef struct {
    unsigned int words[4];
} Packet;

typedef union {
    Quadword quadword;
    Packet packet;
    float vector[4];
} PacketValue;

typedef struct {
    char pad_00[4];
    unsigned char *cursor;
    unsigned short *tag;
    char pad_0C[0x18];
    unsigned char *scratch;
} DisplayList;

typedef struct {
    char pad_00[0x54];
    DisplayList *active;
} DisplayLists;

typedef struct {
    float x;
    float y;
    float z;
} Position;

typedef union {
    unsigned int rgba;
    struct {
        unsigned char rgb[3];
        unsigned char object_index;
    } fields;
} PartColor;

typedef struct {
    PartColor color;
    Position position;
} CratePart;

typedef struct {
    char pad_00[4];
    unsigned int bytes;
    void *data;
} PacketRef;

typedef struct {
    char pad_00[0x10];
    float radius;
    PacketRef *packets;
    char pad_18[4];
    unsigned short packet_count;
    char pad_1E[0xE];
    float scale;
    char pad_30[4];
    void *material;
    char pad_38[0x78];
    CratePart *parts;
    unsigned int part_count;
    char pad_B8[4];
} CrateGroup;

typedef struct {
    char pad_00[4];
    int value;
    char pad_08[0x2C];
} ObjectRecord;

typedef struct {
    char pad_00[4];
    ObjectRecord *records;
} ObjectClass;

typedef struct {
    char pad_00[0x40];
    ObjectClass *class_data;
    unsigned char class_index;
    char pad_45[0x2F];
    unsigned short handle;
    char pad_76[0xA];
} SceneObject;

typedef struct {
    char pad_00[0xC];
    SceneObject *objects;
    char pad_10[0x2C];
    unsigned char group_count;
} CrateScene;

typedef struct {
    unsigned char countdown;
    unsigned char result;
    unsigned char mode;
    char pad_03;
    unsigned char *packet;
} PartCache;

typedef struct {
    float near_distance;
    unsigned char option;
} DrawOptions;

typedef struct {
    DrawOptions *options;
    CrateScene *scene;
    CrateGroup *groups;
    PartCache *cache;
} DrawRequest;

typedef struct {
    SceneObject *object;
    int value;
    unsigned int handle;
} VisibleEntry;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Plane;

extern DisplayLists db_dlist;
extern Packet g_cntTag;
extern Packet D_0022A430;
extern unsigned int D_001F63D4;
extern unsigned int D_001F63D0;
extern unsigned int D_001EF418;
extern unsigned char D_001F689C;
extern unsigned int D_001F6168;
extern VisibleEntry D_0023AC58[];
extern Plane D_00240610[6];

extern void *memset(void *destination, int value, unsigned int size);
extern void dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(DisplayList *list, void *packet);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DisplayList *list, int index, void *packet, int count);
extern void dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai(DisplayList *list, void *packet, int count);
extern void func_1CC498(DrawRequest *request);
extern void func_08F030(void);
extern void func_0A0928(int feature);
extern void func_0A0908(int feature);
extern void func_093EA8(int state);
extern void func_0A0BC0(int arg);
extern void func_0A0A20(unsigned int color);
extern void func_0A0A70(int arg);
extern void func_0A0A10(int arg);
extern void func_0A0AA0(float x, float y);
extern void func_0A0B78(float x, float y);
extern int func_099328(int index, int alternate);
extern void func_0941B0(void *material, unsigned int pass, unsigned int texture, int flags);
extern int func_07B428(Position *position, float radius);
extern char *func_1CB9D8(int packet, int result, int request, CrateGroup *group,
                         int object, unsigned char *position, int mode);
extern void func_08CD00(unsigned int color);
extern void func_08CF40(int position, int mode, int a2, int a3);
extern void func_0A1D08(int program);
extern void func_0A1C30(void);

static __inline__ void append_unpack(DisplayList *list, unsigned int command,
                                     const PacketValue *value)
{
    unsigned char *cursor;

    *(Packet *)list->tag = g_cntTag;
    *(Quadword *)list->cursor = 0;
    ((unsigned int *)list->cursor)[3] = command;
    *(Quadword *)(list->cursor + 0x10) = value->quadword;
    *list->tag = 2;
    cursor = list->cursor;
    list->cursor = cursor + 0x30;
    list->tag = (unsigned short *)(cursor + 0x20);
}

static __inline__ int inside_planes(const Position *position, float limit)
{
    const Plane *plane;
    for (plane = D_00240610; plane != D_00240610 + 6; ++plane) {
        float projection = position->x * plane->x + position->y * plane->y
                         + position->z * plane->z + plane->w;
        if (projection < limit)
            return 0;
    }
    return 1;
}

void func_1CC810(void *argument)
{
    DrawRequest *request = argument;
    DisplayList *list = db_dlist.active;
    PacketValue unit;
    PacketValue setup;
    PacketValue scale;
    CrateGroup *group;
    CrateGroup *groups_end;
    PartCache *cache_table;
    SceneObject *objects;
    Position *view;
    unsigned int total = 0;
    float near_distance_squared;

    memset(&unit, 0, sizeof(unit));
    unit.vector[3] = 1.0f;
    setup.packet = D_0022A430;
    append_unpack(list, 0x6C01001Cu, &unit);
    append_unpack(list, 0x6C01001Du, &setup);

    D_001F63D4 = 0xFFFFFFFFu;
    D_001F63D0 = 255;
    func_1CC498(request);
    groups_end = request->groups + request->scene->group_count;
    for (group = request->groups; group != groups_end; ++group)
        total += group->part_count;
    if (total == 0)
        return;

    func_08F030();
    func_0A0928(4);
    func_0A0908(5);
    func_0A0908(1);
    func_093EA8(0);
    func_0A0BC0(0);
    func_0A0A20(0xFFFFFFFFu);
    func_0A0A70(0);
    func_0A0A10(1);
    func_0A0AA0(1.0f, 1.0f);
    func_0A0B78(0.0f, 0.0f);
    func_0A0928(14);
    cache_table = request->cache;
    near_distance_squared = request->options->near_distance * request->options->near_distance;
    view = (Position *)(func_099328(D_001EF418, 0) + 0x70);
    D_001F689C = request->options->option;
    objects = request->scene->objects;
    groups_end = request->groups + request->scene->group_count;

    for (group = request->groups; group != groups_end; ++group) {
        CratePart *part;
        CratePart *parts_end;
        PacketRef *group_packets;
        PacketRef *packets_end;
        float radius;
        if (group->part_count == 0)
            continue;

        func_0941B0(group->material, 0, 0, 0);
        group_packets = group->packets;
        packets_end = group_packets + group->packet_count;
        radius = group->radius;
        parts_end = group->parts + group->part_count;
        for (part = group->parts; part != parts_end; ++part) {
            float dx = view->x - part->position.x;
            float dy = view->y - part->position.y;
            float dz = view->z - part->position.z;
            int near = dx * dx + dy * dy + dz * dz < near_distance_squared;
            int visibility = near ? func_07B428(&part->position, radius) : 0;
            unsigned int index = part->color.fields.object_index;
            PartCache *cache = &cache_table[index];
            unsigned int result = 0;

            if (cache->countdown != 0) {
                --cache->countdown;
                if (cache->countdown == 0) {
                    unsigned char *packet = cache->packet;
                    func_1CB9D8((int)packet, (int)&result, (int)request, group,
                                (int)&objects[index], (unsigned char *)&part->position, cache->mode);
                    cache->result = result;
                    if (visibility)
                        dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(db_dlist.active, packet);
                } else if (near) {
                    DisplayList *draw_list = db_dlist.active;
                    unsigned char *packet = draw_list->scratch - 0xA0;
                    draw_list->scratch = packet;
                    func_1CB9D8((int)packet, (int)&result, (int)request, group,
                                (int)&objects[index], (unsigned char *)&part->position, 3);
                    dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(db_dlist.active, packet);
                }
            } else {
                if (visibility)
                    dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(db_dlist.active, cache->packet);
                result = cache->result;
            }

            if (visibility) {
                float reciprocal;
                PacketRef *packet;

                func_08CD00((part->color.rgba & 0x00FFFFFFu) | 0xFF000000u);
                func_08CF40((int)&part->position, 2, 0, 0);
                func_0A1D08(visibility == 3 ? 20 : 17);
                reciprocal = 1.0f / group->scale;
                memset(&scale, 0, sizeof(scale));
                scale.vector[3] = 1.0f;
                scale.vector[2] = reciprocal;
                scale.vector[0] = reciprocal;
                scale.vector[1] = reciprocal;
                dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(db_dlist.active, 0, &scale, 1);
                func_0A1C30();

                packet = group_packets;
                do {
                    dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai(
                        db_dlist.active, packet->data, packet->bytes >> 4);
                    ++packet;
                } while (packet != packets_end);

                if (inside_planes(&part->position, -radius) && D_001F6168 != 16) {
                    SceneObject *object = &objects[index];
                    VisibleEntry *entry = &D_0023AC58[D_001F6168++];
                    entry->object = object;
                    entry->value = object->class_data->records[object->class_index].value;
                    entry->handle = ~(unsigned int)object->handle;
                }
            }
        }
    }

    D_001F689C = 0;
    func_0A0908(4);
    func_0A0928(10);
}
