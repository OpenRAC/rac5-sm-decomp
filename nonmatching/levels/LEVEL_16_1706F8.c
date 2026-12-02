/* USA LEVEL_16:1706F8. The RobotHeadMP update scales the stored vector
 * every call. State 8 can burst the debris and release both effect slots.

 * Pinned link pending. Compare the vector update schedule and cleanup calls.
 */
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
    float vector[3];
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

void func_1706F8(Obj *obj)
{
    State *state;
    Links *links;
    float scale;
    const float *value;

    scale = obj->model->entries[obj->part_index].part->scale_record->scale;
    state = obj->state;
    links = obj->links;
    value = (const float *)func_07D310(0x24, 1);
    state->vector[0] = scale * value[0];
    state->vector[1] = scale * value[1];
    state->vector[2] = scale * value[2];

    if (obj->mode == 8 && func_06FB50(obj, 0) != 0) {
        func_157AC0(obj->matrix.rows);
        if (state->effect != 0xFFFF) {
            func_086440(&D_001DE3F8[state->pool_index], state->effect);
            state->effect = 0xFFFF;
        }
        func_14B0E0(links->attachment, state->attachment_index);
    }
}
