/* USA LEVEL_09:18A388, measured with pinned.
 * Linked 668/700 bytes; 168 differing words at fixed offsets, first word at +0x8.
 * Reopen with a measured source form that recovers the saved actor and record register allocation.
 */

/* USA LEVEL_09.REL:0x18A388. Initializes NanoBot state and its spatial registration. */
typedef struct Actor Actor;

typedef struct {
    unsigned char unknown_00[0xC];
    void *field_0C;
    void *field_10;
    void *field_14;
    unsigned char unknown_18[0x10];
    float factor;
    unsigned char unknown_2C[8];
} ModelEntry;

typedef struct {
    unsigned char unknown_00[4];
    ModelEntry *entries;
    unsigned char unknown_08[0x37];
    unsigned char field_3F;
} Model;

typedef struct {
    unsigned char unknown_00[0xDC];
    void (*draw)(Actor *);
} Render;

typedef struct {
    unsigned char unknown_00[0x2C];
    Actor *target;
    unsigned char unknown_30[0x1C];
    Actor *group;
    Actor *alternate;
    Actor *required;
    float origin[3];
    unsigned char field_64;
    unsigned char alternate_active;
    unsigned char field_66;
    unsigned char unknown_67;
    float scale;
} Params;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Actor *object;
    float low[3];
    float high[3];
    unsigned char wide;
    unsigned char unknown_21;
    unsigned short flags;
} Segment;

struct Actor {
    unsigned char unknown_00[0x30];
    float position[3];
    unsigned char unknown_3C[4];
    Model *model;
    unsigned char index;
    unsigned char mode;
    unsigned char unknown_46[2];
    Render *render;
    unsigned char unknown_4C[8];
    Params *params;
    Segment *segment;
    unsigned char unknown_5C[8];
    unsigned int flags;
    unsigned char unknown_68[0xE];
    unsigned char field_76;
    unsigned char field_77;
    unsigned int field_78;
};

typedef struct {
    unsigned char unknown_00[0x68];
} Pool;

typedef struct {
    struct {
        float scale;
        float unknown[3];
    } variant[4];
} LevelParams;

extern LevelParams D_00203A00[];
extern int D_002043F0;
extern Pool D_00216E78[];
extern unsigned int D_001F2730;
extern unsigned int D_0027F55C;

extern void func_163230(char *group, char *member, int callback);
extern void func_18B488(Actor *actor);
extern void func_18B980(Actor *actor);
extern int func_027298(void);
extern void func_0133E8(Segment *segment, Actor *actor, int mode, int flags);
extern void func_0919C8(Pool *pool, Segment *segment, float *low, float *high, unsigned int options);
extern int func_02E790(unsigned char *params, void *owner);

static __inline__ unsigned int segment_options(Actor *actor)
{
    Model *model = actor->model;
    ModelEntry *entry = &model->entries[actor->index];
    unsigned int flags = actor->flags;
    unsigned int options = (flags & 0x1420) | 1;

    if (entry->field_0C != 0)
        options |= 0x80;
    if (entry->field_10 != 0)
        options |= 0x100;
    if (entry->field_14 != 0)
        options |= 0x200;
    if (model->field_3F == 1)
        options |= 0x800;
    if (flags & 8)
        options |= 0x400;
    return options;
}

int func_18A388(Actor *actor)
{
    Params *params = actor->params;
    Segment *segment = actor->segment;
    Actor *owner;
    float low[3], high[3];
    unsigned int options;
    int index;

    actor->field_78 = (actor->field_78 & 0xFFF0FFFF) | 0x10000;
    if (actor->mode > 2 || params->target == 0)
        return 0;

    if (params->group != 0)
        func_163230((char *)params->group, (char *)actor, (int)func_18B488);
    if (params->required == 0)
        return 0;
    if (actor->mode == 2) {
        if (params->alternate == 0)
            return 0;
        params->alternate_active = 1;
    } else {
        params->alternate_active = 0;
    }

    actor->render->draw = func_18B980;
    params->origin[0] = actor->position[0];
    params->origin[1] = actor->position[1];
    params->origin[2] = actor->position[2];
    params->field_66 = 0;
    params->field_64 = 0xFF;
    index = func_027298();
    params->scale = D_00203A00[D_002043F0 - 1].variant[index].scale;
    actor->field_76 = 0x40;
    actor->field_77 = 0x40;
    actor->model->entries[actor->index].factor = 0.9f;
    func_0133E8(segment, actor, 1, 0x1010);

    owner = segment->object;
    low[0] = segment->low[0] + owner->position[0];
    low[1] = segment->low[1] + owner->position[1];
    low[2] = segment->low[2] + owner->position[2];
    high[0] = segment->high[0] + owner->position[0];
    high[1] = segment->high[1] + owner->position[1];
    high[2] = segment->high[2] + owner->position[2];
    options = segment_options(owner);
    segment->pool = segment->wide;
    func_0919C8(&D_00216E78[segment->wide], segment, low, high, options | segment->flags);
    func_02E790((unsigned char *)params, actor);
    D_001F2730 = (D_001F2730 & 0xF800FFFF) | (D_0027F55C << 16);
    return 1;
}
