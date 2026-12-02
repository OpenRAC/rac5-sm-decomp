/* 556 of 584 bytes in USA LEVEL_02, first difference +0x38.
 * Revisit the state validation and indirect owner fallback.
 */
typedef struct Object Object;
typedef void (*ObjectCallback)(Object *);

struct Seg0133E8;
struct Src0133E8;
struct Owner;

typedef struct {
    char pad_00[0x28];
    float response;
    char pad_2c[8];
} PoseRecord;

typedef struct {
    char pad_00[4];
    PoseRecord *records;
} Pose;

typedef struct {
    char pad_00[0xDC];
    ObjectCallback update;
    ObjectCallback update_reaction;
} PoseRuntime;

typedef struct {
    char pad_00[0x60];
    unsigned char count;
} OwnerState;

typedef struct {
    char pad_00[0x40];
    void *model;
    char pad_44[0x14];
    OwnerState *state;
} OwnerResource;

typedef struct {
    char pad_00[0x14];
    unsigned short type;
} ReactionResource;

typedef struct {
    char pad_00[0x2C];
    int enabled;
    ReactionResource *reaction;
    char pad_34[4];
    union {
        unsigned int offset;
        OwnerResource *owner;
    } owner;
    void *alternate_reaction;
    char pad_40[4];
    unsigned char reaction_flags;
} Settings;

typedef struct {
    char motion[0x44];
    char segment[0x24];
    char pad_68[0x2C];
} State;

struct Object {
    char pad_00[0x30];
    float position[4];
    Pose *pose;
    unsigned char pose_index;
    unsigned char state;
    char pad_46[2];
    PoseRuntime *pose_runtime;
    char pad_4c[8];
    Settings *settings;
    State *combat;
    char pad_5c[8];
    unsigned int flags;
    char pad_68[0x10];
    unsigned int packed_flags;
};

extern unsigned char *D_0021BD54;
extern void *memset(void *, int, unsigned int);
extern int func_030188(unsigned char *, void *);
extern void func_090250(void *, unsigned char, unsigned char);
extern int func_092660(struct Owner *, int);
extern int func_014AA0(int, int, int, float);
extern void func_0133D0(struct Seg0133E8 *, struct Src0133E8 *, int, int);
extern void func_183A70(char *, char *, int);
extern void func_1BEC90(Object *);
extern void func_1C0860(Object *);
extern void func_1C0BA8(Object *);
extern void func_1BEE60(Object *, unsigned char, unsigned char);

static __inline__ void RegisterOwner(Object *object, Settings *settings,
                                    ObjectCallback fallback)
{
    if (settings->owner.offset != 0) {
        OwnerResource *owner = (OwnerResource *)(D_0021BD54 + settings->owner.offset);
        if (owner->model != 0) {
            settings->owner.owner = owner;
            if (owner->state->count < 12)
                func_183A70((char *)owner, (char *)object, (int)fallback);
            return;
        }
        settings->owner.owner = 0;
    }

    if (fallback != 0)
        fallback(object);
}

int func_1BDA40(Object *object)
{
    State *state = object->combat;
    Settings *settings = object->settings;
    unsigned char current;

    memset(state, 0, sizeof(*state));
    if (settings->enabled == 0 || func_030188((unsigned char *)settings, object) != 1)
        return 0;

    func_090250(state->motion, 15, 1);
    func_092660((struct Owner *)object->pose_runtime, (int)state);

    current = object->state;
    if (current == 0) {
        if (!func_014AA0((int)object->position, 0, 1, 2.0f))
            return 0;
    } else if (current == 1 || current == 3) {
        if (settings->reaction == 0 || settings->reaction->type != 2)
            return 0;
        if (current == 3 && settings->alternate_reaction == 0)
            return 0;
    } else if (current != 4 || settings->reaction == 0) {
        return 0;
    }

    object->pose->records[object->pose_index].response = 0.5f;
    object->packed_flags = (object->packed_flags & 0xFFF0FFFF) | 0x20000;
    object->flags = (object->flags & ~0x20u) | ((settings->reaction_flags & 1) << 5) | 0x1000;
    func_0133D0((struct Seg0133E8 *)state->segment,
                (struct Src0133E8 *)object, 1, 0x10);
    if (settings->reaction_flags == 0)
        RegisterOwner(object, settings, func_1BEC90);

    object->pose_runtime->update = func_1C0860;
    object->pose_runtime->update_reaction = func_1C0BA8;
    func_1BEE60(object, 0xFF, object->state);
    return 1;
}
