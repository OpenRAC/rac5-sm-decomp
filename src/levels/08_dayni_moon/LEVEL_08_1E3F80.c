/* RAC5 role
 * Symbol: func_1E3F80
 * Name: UpdateEffectsByState
 * Kind: descriptive
 * Subsystem: Actors / Damage effects
 * Confidence: medium
 * Behavior: Updates the effects of an actor. In state 6 it emits particles
 *   from its attach points, plays the sound and spawns the record keyed by its
 *   owner slot, and releases its claim. In any other state it reads the matrix
 *   of attach point 7, rotates its first three rows one place, and passes the
 *   matrix with the timer divided by 35 and the height of the actor to the
 *   damage effect update.
 * Evidence: func_1E11C8 emits one particle per point of D_00274C48,
 *   func_1FCDB8 plays a positional sound and starts a keyed record,
 *   func_0845F8 tears down an active object and func_21AEB8 updates damage
 *   effects. The class of the actor and the meaning of state 6 are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1E3F80; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1E3F80 */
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

extern EffectTable D_003EA370;
extern EffectSpec D_00274C48;

extern void func_1E11C8(Actor *actor, EffectTable *table, EffectSpec *spec);
extern void func_1FCDB8(Actor *actor, int owner, StateView *record);
extern void func_0845F8(Actor *actor, int notify);
extern float func_084F28(Actor *actor, Matrix *matrix, int index);
extern void func_21AEB8(float phase, float height, void *effect, Matrix *matrix, Actor *actor);

static __inline__ void copy_xyz(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_1E3F80(void *context)
{
    Actor *actor = context;
    StateView *record = actor->record;

    if (actor->state == 6) {
        OwnerSlot *owner = actor->owner;

        func_1E11C8(actor, &D_003EA370, &D_00274C48);
        func_1FCDB8(actor, owner->first, record);
        func_0845F8(actor, 1);
    } else {
        Matrix matrix;
        Vec3 third;

        func_084F28(actor, &matrix, 7);
        copy_xyz(&third, &matrix.row[2].xyz);
        copy_xyz(&matrix.row[2].xyz, &matrix.row[0].xyz);
        copy_xyz(&matrix.row[0].xyz, &matrix.row[1].xyz);
        copy_xyz(&matrix.row[1].xyz, &third);
        func_21AEB8(record->timer / 35.0f, actor->height, &record->effect, &matrix, actor);
    }
}
