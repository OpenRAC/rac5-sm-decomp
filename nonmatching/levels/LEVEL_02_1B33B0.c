/* 456 of 480 bytes in USA LEVEL_02, first difference +0x8.
 * Revisit the common failure exit and indirect owner fallback.
 */
typedef struct Object Object;
typedef void (*InitializeReaction)(Object *);

struct Seg0133E8;
struct Src0133E8;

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
    char pad_00[0x60];
    unsigned char count;
} OwnerState;

typedef struct {
    char pad_00[0x40];
    void *model;
    char pad_44[0x14];
    OwnerState *state;
} Owner;

typedef struct {
    char pad_00[0x2C];
    int enabled;
    void *reaction;
    void *switches;
    union {
        unsigned int offset;
        Owner *owner;
    } owner;
} Settings;

typedef struct {
    char pad_00[0x1C];
    char segment[0x24];
    char pad_40[4];
    float lifetime;
    char pad_48[0xC];
    unsigned char switch_index;
} State;

struct Object {
    char pad_00[0x30];
    float position[4];
    Pose *pose;
    unsigned char pose_index;
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    State *combat;
    char pad_5c[8];
    unsigned int flags;
    char pad_68[0x10];
    unsigned int packed_flags;
};

extern unsigned char *D_0021BD54;
extern const float D_0022ED80[][4][4];
extern int D_0022F770;
extern int func_028A78(void);
extern int func_030188(unsigned char *, void *);
extern int func_014AA0(int, int, int, float);
extern void func_0133D0(struct Seg0133E8 *, struct Src0133E8 *, int, int);
extern void func_183A70(char *, char *, int);
extern void func_1B3DB8(Object *);
extern void func_1B3F68(Object *, unsigned char, unsigned char);

static __inline__ void RegisterOwner(Object *object, Settings *settings,
                                    InitializeReaction fallback)
{
    if (settings->owner.offset != 0) {
        Owner *owner = (Owner *)(D_0021BD54 + settings->owner.offset);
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

int func_1B33B0(Object *object)
{
    State *state = object->combat;
    Settings *settings = object->settings;
    int index;

    state->switch_index = 0xFF;
    if (settings->enabled == 0 ||
        func_030188((unsigned char *)settings, object) != 1 ||
        settings->reaction == 0 ||
        (settings->switches == 0 && object->state == 1) ||
        !func_014AA0((int)object->position, 0, 1, 2.0f) ||
        object->state >= 2)
        return 0;

    object->packed_flags = (object->packed_flags & 0xFFF0FFFF) | 0x20000;
    object->flags |= 0x1000;
    object->pose->records[object->pose_index].response = 0.3f;
    func_0133D0((struct Seg0133E8 *)state->segment,
                (struct Src0133E8 *)object, 1, 0x10);

    RegisterOwner(object, settings, func_1B3DB8);
    index = func_028A78();
    state->lifetime = D_0022ED80[D_0022F770 - 1][index][0];
    func_1B3F68(object, 0xFF, object->state);
    return 1;
}
