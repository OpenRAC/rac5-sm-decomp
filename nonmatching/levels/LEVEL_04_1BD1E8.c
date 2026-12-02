/* The pinned build first differs at +0xE0 in Metalis and +0x28 in
   Dayni Moon. Revisit the call-delay scheduling of the phase division and
   qualify the five local calls and two data bindings in Dayni Moon. */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} MatrixRow;

typedef struct {
    MatrixRow row[4];
} Matrix;

typedef struct {
    unsigned int first;
    unsigned short second;
    unsigned short third;
    unsigned int fourth;
} EffectState;
typedef struct EffectTable EffectTable;
typedef struct EffectSpec EffectSpec;

typedef struct {
    int first;
} OwnerSlot;

typedef struct Src1D7E38 {
    char pad00[0x18];
    EffectState effect;
    char pad24[4];
    float timer;
} StateView;

typedef struct Obj1D7E38 {
    char pad00[0x34];
    float height;
    char pad38[0xD];
    unsigned char state;
    char pad46[0xE];
    OwnerSlot *owner;
    StateView *record;
} Actor;

extern EffectTable D_003B3288;
extern EffectSpec D_002407D8;

extern void func_1BA350(Actor *actor, EffectTable *table, EffectSpec *spec);
extern void func_1D7E38(Actor *actor, int owner, StateView *record);
extern void func_07FAE8(Actor *actor, int notify);
extern float func_080418(Actor *actor, Matrix *matrix, int index);
extern void func_1F0B48(float phase, float height, void *effect, Matrix *matrix, Actor *actor);

static __inline__ void copy_xyz(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_1BD1E8(void *context)
{
    Actor *actor = context;
    StateView *record = actor->record;

    if (actor->state == 6) {
        OwnerSlot *owner = actor->owner;

        func_1BA350(actor, &D_003B3288, &D_002407D8);
        func_1D7E38(actor, owner->first, record);
        func_07FAE8(actor, 1);
    } else {
        Matrix matrix;
        Vec3 third;

        func_080418(actor, &matrix, 7);
        copy_xyz(&third, &matrix.row[2].xyz);
        copy_xyz(&matrix.row[2].xyz, &matrix.row[0].xyz);
        copy_xyz(&matrix.row[0].xyz, &matrix.row[1].xyz);
        copy_xyz(&matrix.row[1].xyz, &third);
        func_1F0B48(record->timer / 35.0f, actor->height, &record->effect, &matrix, actor);
    }
}
