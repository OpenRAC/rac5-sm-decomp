/* USA LEVEL_15.REL and LEVEL_21.REL at 0x106200.
 * Linked with pinned, 540 of 540 bytes.
 * 78 differing words by offset, first difference at +0x4.
 * Compare floating-point register saves under an existing trial route, then
 * review the lifetimes of the two list cursors.
 */
typedef struct Entity Entity;
typedef struct {
    void (*init)(Entity *);
    void (*update)(Entity *);
    char pad08[0xC];
    void (*post_pose)(Entity *);
    char pad18[4];
} StateCallbacks;

typedef struct {
    StateCallbacks *states;
    char pad04[4];
} ClassCallbacks;

typedef struct {
    char pad00[0xB8];
    char *input;
    int output;
} PoseContext;

typedef struct {
    char pad00[0x18];
    float yaw;
    char pad1C[8];
    float pitch;
    char pad28[8];
} Owner;

typedef struct {
    char bytes[0xCC];
} Anim;

typedef struct {
    char bytes[0x250];
} Cfg;

typedef struct {
    char pad00[0x18];
    float value;
    char pad1C[0x14];
} Transform;

typedef struct {
    int index;
    char pad04[0x18];
} ScaleSlot;

typedef struct {
    float value;
    char pad04[4];
} Scale;

struct Entity {
    Entity *next;
    int state;
    char pad08;
    unsigned char notify;
    char pad0A[0xB6];
    float point[3];
    char padCC[0x198];
    float range;
    char pad268[0x10];
    Owner owners[8];
    Scale scale[2];
    char pad408[0x28];
    int *class_data;
    char pad434[4];
    PoseContext *pose;
};

typedef struct List {
    struct List *next;
    char pad04[8];
    Entity **first;
} List;

typedef struct {
    char pad00[8];
    List *list;
} Scene;

extern char *D_0014AEF4;
extern char D_001838B0[];
extern int D_00183860;
extern Cfg D_002EE440[8];
extern Anim D_002ED2E8[8];
extern Transform D_001858B0[];
extern const ScaleSlot D_0016FCE8[2];
extern ClassCallbacks D_0016FD68[];
extern const char D_0016FC68[];

extern float fabsf(float);
extern void func_133AC8(const float *, int, int, int, float);
extern void func_0702B8(void);
extern void func_06D880(PoseContext *);
extern void func_0FF5C0(Owner *, Anim *, Cfg *, char *);
extern void func_070308(void);

void func_106200(Scene *scene)
{
    List *list;
    Entity *entity;
    PoseContext *pose;
    Owner *owner;
    Anim *animation;
    Cfg *config;
    const ScaleSlot *slot;
    Scale *scale;
    StateCallbacks *callbacks;
    int i;
    float range;

    for (list = scene->list; list; list = list->next) {
        for (entity = *list->first; entity; entity = entity->next) {
            if (entity->notify) {
                range = entity->range * (1.0f / 30.0f);
                range = (range + 1.0f - fabsf(1.0f - range)) * 0.5f * 200.0f;
                func_133AC8(entity->point, (int)D_0016FC68, 0x10, 0x10, range);
                continue;
            }

            pose = entity->pose;
            D_0014AEF4 = pose->input;
            func_0702B8();
            func_06D880(pose);
            owner = entity->owners;
            animation = D_002ED2E8;
            config = D_002EE440;
            do {
                func_0FF5C0(owner, animation, config, (char *)D_001858B0);
                ++owner;
                ++animation;
                ++config;
            } while (config < D_002EE440 + 8);

            slot = D_0016FCE8;
            scale = entity->scale;
            i = 1;
            do {
                D_001858B0[slot->index].value *= scale->value;
                ++slot;
                ++scale;
            } while (--i >= 0);
            func_070308();
            pose->output = D_00183860;
            D_0014AEF4 = D_001838B0;

            callbacks = &D_0016FD68[*entity->class_data].states[entity->state];
            if (callbacks->post_pose)
                callbacks->post_pose(entity);
        }
    }
}
