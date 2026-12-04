/* USA LEVEL_03.REL [0x1D4B60, 0x1D4D00). The GNU EE trial route
 * links 416 bytes with 26 differing words from +0x3C. Retry with a
 * source-backed position/flag evaluation order and the 1D5020 control.
 */

typedef struct {
    char pad00[0x0C];
    int f0C;
    int f10;
    int f14;
    char pad18[0x1C];
} Template;

typedef struct {
    char pad00[4];
    Template *templates;
    char pad08[0x37];
    unsigned char f3F;
} OwnerInfo;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[4];
    OwnerInfo *info;
    unsigned char template_id;
    char pad45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    char pad00[3];
    unsigned char pool;
    Owner *owner;
    float start[3];
    float end[3];
    unsigned char next_pool;
    char pad21;
    unsigned short flags;
    char pad24[8];
    float time;
    char pad30[0x4A];
    unsigned char table_index;
} Beam;

typedef struct SlotTable SlotTable;

typedef struct {
    char pad00[0x2C];
    SlotTable *slots;
} ActorState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x0E];
    ActorState *state;
    Beam *beam;
    char pad5C[8];
    int flags;
} Actor;

typedef struct {
    char pad00[0x68];
} BeamPool;

extern BeamPool D_0024A578[];
extern void func_094EA0(BeamPool *pool, Beam *beam, float *start, float *end, unsigned int flags);
extern void func_1D3088(Actor *object, int mode);
extern int func_168260(SlotTable *self, Actor *object, int extra, float x, float y);

static __inline__ void add_position(float *out, float *offset, float *position)
{
    out[0] = offset[0] + position[0];
    out[1] = offset[1] + position[1];
    out[2] = offset[2] + position[2];
}

void func_1D4B60(void *object, float time)
{
    Actor *actor = object;
    ActorState *state = actor->state;
    Beam *beam = actor->beam;

    if (actor->mode == 8) {
        float start[3];
        float end[3];
        Owner *owner;
        Template *entry;
        unsigned int flags;
        unsigned int base;
        unsigned int pool;

        actor->flags &= ~0x400;
        owner = beam->owner;
        add_position(start, beam->start, owner->position);
        add_position(end, beam->end, owner->position);

        base = owner->flags & 0x1420;
        entry = &owner->info->templates[owner->template_id];
        flags = base | 0x81;
        if (entry->f0C == 0)
            flags = base | 1;
        if (entry->f10 != 0)
            flags |= 0x100;
        if (entry->f14 != 0)
            flags |= 0x200;
        if (owner->info->f3F == 1)
            flags |= 0x800;
        if ((owner->flags >> 3) & 1)
            flags |= 0x400;

        pool = beam->next_pool;
        beam->pool = pool;
        func_094EA0(&D_0024A578[pool], beam, start, end, flags | beam->flags);
        func_1D3088(actor, 0x1D);
        beam->time = time;
        beam->table_index = func_168260(state->slots, actor, (int)state, 0.5f, 1.0f);
    }
}
