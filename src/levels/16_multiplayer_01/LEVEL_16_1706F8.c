/* RAC5 role
 * Symbol: func_1706F8
 * Name: RobotHeadMP_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Robot head
 * Confidence: medium
 * Behavior: Scales the vector that func_07D310 returns for entry 0x24 by the
 *   scale of the object's current model part and stores it in the state
 *   record. When the object is in mode 8 and func_06FB50 reports true, it
 *   bursts the head at the object's transform, releases the state's effect
 *   handle and detaches the attachment from its owner.
 * Evidence: func_157AC0 receives the object's matrix, func_086440 releases
 *   an effect of the pool table D_001DE3F8, and func_14B0E0 removes the
 *   attachment slot. The handle value 0xFFFF means that no effect is running.
 *   The meaning of mode 8 is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1706F8; one complete USA placement
 */

/* LEVEL_16.REL:0x1706F8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float rows[16];
} Matrix;

typedef struct {
    char pad_00[0x10];
    float scale;
} ScaleRecord;

typedef struct {
    char pad_00[0x1C];
    ScaleRecord *scale_record;
} Part;

typedef struct {
    char pad_00[4];
    Part *part;
    char pad_08[0x2C];
} PartEntry;

typedef struct {
    char pad_00[4];
    PartEntry *entries;
} Model;

typedef struct {
    char bytes[0x68];
} EffectPool;

typedef struct {
    char pad_00[0x30];
    void *attachment;
} Links;

typedef struct {
    unsigned short effect;
    char pad_02;
    unsigned char pool_index;
    char pad_04[0x30];
    Vec3 vector;
    char pad_40[0x28];
    unsigned char attachment_index;
} State;

typedef struct {
    Matrix matrix;
    Model *model;
    unsigned char part_index;
    unsigned char mode;
    char pad_46[0x0E];
    Links *links;
    State *state;
} Obj;

extern EffectPool D_001DE3F8[];
extern char *func_07D310(unsigned int index, int enabled);
extern int func_06FB50(Obj *obj, int flag);
extern void func_157AC0(float *matrix);
extern void func_086440(EffectPool *pool, unsigned int effect);
extern void func_14B0E0(void *attachment, int index);

static __inline__ void ScaleVector(Vec3 *out, float scale, const Vec3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void ReleaseEffect(EffectPool *pool, unsigned short *effect)
{
    if (*effect != 0xFFFF) {
        func_086440(pool, *effect);
        *effect = 0xFFFF;
    }
}

void func_1706F8(Obj *obj)
{
    State *state = obj->state;
    Links *links = obj->links;
    float scale = obj->model->entries[obj->part_index].part->scale_record->scale;

    ScaleVector(&state->vector, scale, (Vec3 *)func_07D310(0x24, 1));
    if (obj->mode == 8 && func_06FB50(obj, 0)) {
        func_157AC0(obj->matrix.rows);
        ReleaseEffect(&D_001DE3F8[state->pool_index], &state->effect);
        func_14B0E0(links->attachment, state->attachment_index);
    }
}
