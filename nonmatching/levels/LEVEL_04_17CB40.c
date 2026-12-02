/* USA LEVEL_04.REL:0x17CB40, 368 bytes. Select a navigation target.
 * Only the successful fallback paths enter state 4.
 * gnu-ee-trial / gnu-ee-trial, -quiet -O2 -G0: 396 bytes, 97 differing
 * words at the reference pose, first at +0x00. Reopen with a measured
 * query result lifetime across both search calls.
 */
typedef struct {
    char *target;
} QueryResult;

typedef struct {
    int navigation;
} Config;

typedef struct {
    char pad00[0xB8];
    char *target;
    float retryDistance;
} NavRecord;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[9];
    unsigned char state;
    unsigned char strictResult;
    char pad47[0xD];
    Config *config;
    NavRecord *record;
} Obj;

extern QueryResult *func_1D5470(int navigation, Obj *obj, float *pos,
                               float *distance, int mode, float minRadius,
                               float maxRadius, float minTest, float maxTest);
extern int func_1D63B8(void *navigation, void *pos, void *oldTarget,
                       void *target, float ratio);
extern int func_1D60A8(void *navigation, float *pos, char *oldTarget,
                       char *target, float *thresholds);
extern float D_00243710[];

void func_17CB40(Obj *obj)
{
    Config *config = obj->config;
    NavRecord *record = obj->record;
    char *oldTarget = record->target;
    QueryResult *result;
    char *target;
    int replacement;

    result = func_1D5470(config->navigation, obj, obj->pos, 0, 0, 0.0f,
                          1.0000000150474662e30f, 0.8660253882408142f,
                          1.000100016593933f);
    target = result != 0 ? result->target : 0;
    record->target = target;
    if (target == 0) {
        result = func_1D5470(config->navigation, obj, obj->pos, 0, 0, 0.0f,
                              1.0000000150474662e30f, -1.0f,
                              1.000100016593933f);
        target = result != 0 ? result->target : 0;
        record->target = target;
    }
    if (target == 0) {
        obj->state = 2;
        return;
    }
    replacement = func_1D63B8((void *)config->navigation, obj->pos,
                               oldTarget, record->target,
                               record->retryDistance / 20.0f);
    if (replacement != 0) {
        record->target = (char *)replacement;
        obj->strictResult = 1;
        obj->state = 4;
        return;
    }
    replacement = func_1D60A8((void *)config->navigation, obj->pos,
                               oldTarget, record->target, D_00243710);
    if (replacement != 0) {
        record->target = (char *)replacement;
        obj->strictResult = 0;
        obj->state = 4;
    }
}
