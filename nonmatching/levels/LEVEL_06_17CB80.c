/* USA Lvl06Door initializer. The pinned link has 1172 of 1212 bytes
 * with 299 differing words from +0 in Challax. Retry with independently
 * confirmed per-module bindings and the early relocation branch layout.
 */

typedef struct Actor Actor;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Position;

typedef struct {
    char pad00[4];
    Position *anchors;
    char pad08[0x0C];
    unsigned short anchor_count;
} AnchorSet;

typedef struct {
    int mesh;
    unsigned int key;
    int handle;
} DoorMaterial;

typedef struct {
    char pad00[0x0C];
    void *part_0c;
    void *part_10;
    void *part_14;
    char pad18[8];
    int mesh;
    char pad24[0x10];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char registration_kind;
} Model;

typedef struct {
    Actor *link_00;
    void *link_04;
    void *link_08;
    AnchorSet *anchors;
    float duration;
    float step;
    DoorMaterial *material;
    char pad1c[0x1D];
    unsigned char closed;
    char pad3a[2];
    Actor *controller;
    Actor *link_40;
    void *link_44;
    Actor *link_48;
    void *link_4c;
    Actor *link_50;
    void *link_54;
} Door;

typedef struct {
    unsigned int field_00;
    char pad04[0xA];
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    unsigned int field_14;
    char pad18[4];
    unsigned int field_1c;
} Registration;

typedef struct {
    char data[0x68];
} Pool;

struct Actor {
    char pad00[0x30];
    float x;
    float y;
    float z;
    char pad3c[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    unsigned char status;
    char pad47[0xD];
    Door *door;
    Registration *registration;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float scale;
    char pad74[2];
    unsigned char shade;
    unsigned char light;
};

extern char *D_001F5994;
extern DoorMaterial D_001F76D0[];
extern Pool D_0021C478[];
extern void func_15EB70(char *object, char *member, int callback);
extern void func_17DE20(char *object);
extern int func_07B530(Position *first, Position *second, Actor *source);
extern void func_08E1C0(Pool *pool, Registration *registration, Position *first,
                        Position *second, unsigned int flags);

static __inline__ int relocate(void **slot)
{
    unsigned int offset = (unsigned int)*slot;
    if (!offset)
        return 0;
    *slot = D_001F5994 + offset;
    return 1;
}

static __inline__ int relocate_actor(Actor **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Actor *actor;

    if (!offset)
        return 0;
    actor = (Actor *)(D_001F5994 + offset);
    if (actor->model) {
        *slot = actor;
        return 1;
    }
    *slot = 0;
    return 0;
}

int func_17CB80(Actor *object)
{
    Door *door = object->door;
    Registration *registration = object->registration;
    AnchorSet *anchors;
    Position *anchor;
    ModelEntry *part;
    Position first;
    Position second;
    unsigned int flags;
    unsigned int i;

    if (object->flags & 0x200000)
        return -1;
    if (object->mode > 4)
        return 0;

    relocate_actor(&door->link_00);
    relocate(&door->link_04);
    relocate(&door->link_08);
    relocate(&door->link_44);
    relocate(&door->link_4c);
    relocate_actor(&door->link_50);
    relocate(&door->link_54);

    if (!door->anchors)
        return 0;
    anchors = (AnchorSet *)(D_001F5994 + (unsigned int)door->anchors);
    door->anchors = anchors;
    if (anchors->anchor_count != 2)
        return 0;

    if (relocate_actor(&door->controller)) {
        func_15EB70((char *)door->controller, (char *)object, (int)func_17DE20);
        object->flags &= ~0x20;
    }
    if (object->mode == 3 && !relocate_actor(&door->link_40))
        return 0;
    if (object->mode == 4 && !relocate_actor(&door->link_48))
        return 0;

    anchor = door->anchors->anchors;
    if (object->mode == 0) {
        object->mode = 7;
        anchor++;
        door->closed = 1;
    } else {
        if (object->mode == 1)
            object->mode = 9;
        else if (object->mode == 2)
            object->mode = 10;
        else if (object->mode == 3)
            object->mode = 12;
        else if (object->mode == 4)
            object->mode = 13;
        door->closed = 0;
    }

    object->scale = 1.0f;
    door->step = (1.0f / door->duration) * 0.033333335f;
    object->x = anchor->x;
    object->y = anchor->y;
    object->z = anchor->z;
    object->light = 0x40;
    object->shade = door->link_08 ? 0xFF : 0x40;
    object->flags |= 0x400;
    object->status = 0;

    part = &object->model->entries[object->part];
    if (part->mesh == D_001F76D0[0].mesh) {
        door->material = &D_001F76D0[0];
    } else {
        for (i = 1; i < 7; ++i) {
            if (part->mesh == D_001F76D0[i].mesh) {
                door->material = &D_001F76D0[i];
                break;
            }
        }
    }
    if (!door->material)
        return 0;

    registration->field_1c = 0;
    registration->kind = 2;
    registration->owner = object;
    registration->field_14 = 0;
    registration->field_00 = 0;

    flags = object->flags & 0x1420;
    flags |= part->part_0c ? 0x81 : 1;
    if (part->part_10)
        flags |= 0x100;
    if (part->part_14)
        flags |= 0x200;
    if (object->model->registration_kind == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;

    if (func_07B530(&first, &second, object)) {
        int pool = 8.0f < second.x - first.x || 8.0f < second.z - first.z;
        registration->pool = pool;
        func_08E1C0(&D_0021C478[pool], registration, &first, &second, flags | 0x10);
    }
    return 1;
}
