/* USA LEVEL_03.REL 0x18B358, 820-byte door initializer.
 * The pinned GNU EE route links 812 bytes with 203 differing words from
 * +0x00 in the frame.
 * Reopen with the collision-query output layout and an accepted branch
 * scheduling control for the model-checked rebases.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct BoundsPoint {
    float x;
    float y;
    float z;
    float w;
} BoundsPoint;

typedef struct PathPoint {
    Vec3 position;
    float w;
} PathPoint;

typedef struct Path {
    char pad_00[4];
    PathPoint *points;
    char pad_08[0xC];
    unsigned short point_count;
} Path;

typedef struct ModelSection {
    char pad_00[0xC];
    void *shape_0C;
    void *shape_10;
    void *shape_14;
    char pad_18[8];
    unsigned int key;
    char pad_24[0x10];
} ModelSection;

typedef struct Model {
    char pad_00[4];
    ModelSection *sections;
    char pad_08[0x37];
    unsigned char flags_3F;
} Model;

typedef struct DoorDescription {
    unsigned int key;
    unsigned int resource_key;
    int resource_handle;
} DoorDescription;

typedef struct Object Object;

typedef union ObjectRef {
    unsigned int offset;
    Object *target;
} ObjectRef;

typedef union PathRef {
    unsigned int offset;
    Path *target;
} PathRef;

typedef struct DoorFields {
    ObjectRef links[3];
    PathRef path;
    float duration;
    float step;
    const DoorDescription *description;
    unsigned int value_1C;
    char pad_20[0x10];
    ObjectRef link_30;
    ObjectRef link_34;
} DoorFields;

typedef struct CollisionState {
    unsigned int next;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char pool;
    Object *object;
    unsigned int value_14;
} CollisionState;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    unsigned char section_index;
    unsigned char mode;
    unsigned char value_46;
    char pad_47[0xD];
    DoorFields *door;
    CollisionState *collision;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
    char pad_74[2];
    unsigned char state_76;
    unsigned char state_77;
};

typedef struct CollisionPool {
    char pad_00[0x68];
} CollisionPool;

extern char *D_0021F414;
extern DoorDescription D_002211A0[5];
extern CollisionPool D_0024A578[];
extern unsigned int func_0272E8(int index, int mask);
extern int func_081B70(void *lower, void *upper, void *object);
extern void func_0951A0(CollisionPool *pool, CollisionState *state,
                       BoundsPoint *lower, BoundsPoint *upper, unsigned int flags);

static __inline__ void resolve_link(ObjectRef *ref)
{
    Object *target;

    if (ref->offset != 0) {
        target = (Object *)(D_0021F414 + ref->offset);
        if (target->model == 0)
            ref->target = 0;
        else
            ref->target = target;
    }
}

static __inline__ void rebase_link(ObjectRef *ref)
{
    if (ref->offset != 0)
        ref->target = (Object *)(D_0021F414 + ref->offset);
}

int func_18B358(Object *object)
{
    DoorFields *door = object->door;
    CollisionState *collision = object->collision;
    PathPoint *point;
    ModelSection *section;
    unsigned int flags;
    unsigned int i;
    unsigned int pool;
    BoundsPoint lower;
    BoundsPoint upper;

    resolve_link(&door->link_30);
    resolve_link(&door->links[0]);
    resolve_link(&door->link_34);
    rebase_link(&door->links[1]);
    rebase_link(&door->links[2]);

    if (door->path.offset == 0)
        return 0;
    door->path.target = (Path *)(D_0021F414 + door->path.offset);
    if (door->path.target->point_count != 2)
        return 0;

    object->timer = 0.0f;
    door->step = (1.0f / door->duration) * 0.033333335f;
    point = door->path.target->points;
    if (object->mode == 5)
        ++point;
    object->position.x = point->position.x;
    object->position.y = point->position.y;
    object->position.z = point->position.z;
    object->state_77 = 80;
    object->state_76 = door->links[2].target != 0 ? 255 : 32;
    object->flags |= 0x400;
    object->value_46 = 0;

    section = &object->model->sections[object->section_index];
    for (i = 0; i < 5; ++i) {
        if (section->key == D_002211A0[i].key) {
            door->description = &D_002211A0[i];
            break;
        }
    }
    if (door->description == &D_002211A0[0] || door->description == &D_002211A0[1]) {
        if (func_0272E8(0x2F, 0xFF) != 0)
            return 0;
    }

    collision->object = object;
    collision->kind = 2;
    collision->value_14 = 0;
    collision->next = 0;
    section = &object->model->sections[object->section_index];
    flags = (object->flags & 0x1420) | 1;
    if (section->shape_0C != 0)
        flags |= 0x80;
    if (section->shape_10 != 0)
        flags |= 0x100;
    if (section->shape_14 != 0)
        flags |= 0x200;
    if (object->model->flags_3F == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    if (func_081B70(&lower, &upper, object)) {
        pool = 8.0f < upper.x - lower.x || 8.0f < upper.z - lower.z;
        collision->pool = pool;
        func_0951A0(&D_0024A578[pool], collision, &lower, &upper, flags);
    }
    door->value_1C = 0;
    return 1;
}
