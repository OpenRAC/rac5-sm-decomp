/* RAC5 role
 * Symbol: func_1C24E0
 * Name: UpdateParticleBurstState
 * Kind: descriptive
 * Subsystem: Moby classes / Enemy state update
 * Confidence: medium
 * Behavior: Per-frame update of one state of an object. When its position
 *   weight is not -1 it counts frames; at frame 14 it starts a particle
 *   effect, picks one of three burst kinds and an end frame between 90 and
 *   119, and until that frame it feeds one burst, or two opposite bursts for
 *   kind 1. It enters state 3 when a point is in range, enters the state
 *   chosen by func_1C3630 or starts animation 11 when the current animation is
 *   over, and on event 11 pushes the object and refreshes the grid entry of
 *   its tracked part.
 * Evidence: func_1C1DF8 is the range test, func_07CAB8 and func_07CD28 test
 *   and start animations, func_1C1E90 changes the state, and func_0DC828 and
 *   func_0E0030 receive the records D_00229570 and D_00398600. The owner class
 *   of the object and the meaning of the event codes 9 and 11 are not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C24E0; one complete USA placement
 */

/* LEVEL_01.REL:0x1C24E0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad_00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char region;
    Object *target;
    Vec3 low;
    Vec3 high;
    unsigned char next_region;
    char pad_21;
    unsigned short extra;
} Part;

typedef struct {
    Vec3 position;
    float weight;
    Part part;
    char pad_34[0x28];
    Vec3 push;
    unsigned char done;
    char pad_69[0x0B];
    float first_accumulator;
    float second_accumulator;
    char pad_7C[4];
    unsigned short time;
    unsigned short end;
    char pad_84;
    unsigned char burst;
    unsigned char kind;
} State;

typedef struct {
    char pad_00[0x10];
    void *checker;
} Config;

struct Object {
    Vec3 side;
    char pad_0C[0x24];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    unsigned char index;
    unsigned char state_45;
    char pad_46[0x0E];
    Config *config;
    State *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct ParticleRecord ParticleRecord;

typedef struct {
    char pad_00[0x4C];
} ShrapnelBurst;

typedef struct {
    char pad_00[0x68];
} Region;

extern const ParticleRecord D_00229570;
extern const Vec3 D_002295B0;
extern const ShrapnelBurst D_00398600[];
extern Region D_0022F6F8[];

extern int rand(void);
extern int func_07CE40(Object *object);
extern void func_0DC828(const void *position, const ParticleRecord *particles, int context);
extern void func_0E0030(const Vec3 *position, const Vec3 *direction, const ShrapnelBurst *burst, float *accumulator);
extern int func_1C1DF8(Object *object);
extern int func_07CAB8(Object *object, int mode);
extern void func_07CD28(Object *object, int id, int a, int b, float f, float g);
extern int func_1C3630(Object *object);
extern void func_1C1E90(Object *object, int state, int next);
extern int func_0145D0(Vec3 *position, Vec3 *delta, void *checker, void *arg, float f);
extern int func_030AB8(Config *config, Vec3 *position, int flag);
extern void func_095858(Region *region, unsigned int handle);
extern void func_095270(Region *region, Part *part, Vec3 *low, Vec3 *high, unsigned int flags);

static __inline__ int RandMod(int n)
{
    return rand() % n;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void SetState(Object *object, unsigned char next)
{
    func_1C1E90(object, object->state_45, next);
}

static __inline__ unsigned int BoundsFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int flags;
    unsigned int base = object->flags & 0x1420;
    unsigned int visible = base | 1;
    unsigned int hidden = base | 0x81;

    flags = entry->flag_0C != 0 ? hidden : visible;
    if (entry->flag_10 != 0) {
        flags |= 0x100;
    }
    if (entry->flag_14 != 0) {
        flags |= 0x200;
    }
    if (object->model->kind == 1) {
        flags |= 0x800;
    }
    if ((object->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ void Release(Region *region, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_095858(region, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void Register(Part *part, Vec3 *low, Vec3 *high, unsigned int flags, unsigned int region)
{
    Release(&D_0022F6F8[part->region], &part->handle);
    part->region = region;
    func_095270(&D_0022F6F8[region], part, low, high, flags);
}

static __inline__ void RefreshPart(Part *part)
{
    Vec3 low;
    Vec3 high;
    Object *target = part->target;

    Add(&low, &part->low, &target->position);
    Add(&high, &part->high, &target->position);
    Register(part, &low, &high, BoundsFlags(target) | part->extra, part->next_region);
}

void func_1C24E0(Object *object)
{
    State *state = object->state;
    Config *config = object->config;
    int event;

    event = func_07CE40(object);
    state->time++;
    if (state->weight != -1.0f) {
        if (state->time == 14) {
            func_0DC828(&state->position, &D_00229570, 0);
            state->burst = 30;
            state->kind = RandMod(3);
            state->first_accumulator = 0.0f;
            state->second_accumulator = 0.0f;
            state->end = RandMod(30) + 90;
        } else if (state->time > 14 && (short)state->time < state->end) {
            if (state->kind == 1) {
                Vec3 back;

                func_0E0030(&state->position, &object->side, &D_00398600[state->kind], &state->first_accumulator);
                Negate(&back, &object->side);
                func_0E0030(&state->position, &back, &D_00398600[state->kind], &state->second_accumulator);
            } else {
                func_0E0030(&state->position, &D_002295B0, &D_00398600[state->kind], &state->first_accumulator);
            }
        }
    }
    if (func_1C1DF8(object)) {
        SetState(object, 3);
    } else if (func_07CAB8(object, 0)) {
        if (event == 9) {
            func_07CD28(object, 11, 0, 1, 0.15f, 0.0f);
            state->done = 1;
            return;
        }
        SetState(object, func_1C3630(object));
    } else if (event == 11) {
        func_0145D0(&object->position, &state->push, config->checker, 0, 0.2f);
        func_030AB8(config, &object->position, 1);
        RefreshPart(&state->part);
    }
}
