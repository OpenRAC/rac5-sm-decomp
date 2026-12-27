/* RAC5 role
 * Symbol: func_07F060
 * Name: CreateEmitterEntry
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: medium
 * Behavior: Requests one entry and copies the emitter vector and configured size. Sets
 *   unit scale and enables the entry with a rate adjusted for 1/25 second.
 * Evidence: The rate divides the scaled parameter by its period. A failed allocation
 *   skips every write.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x07F218
 */
typedef struct Vec3 {
    float x;
    float y;
    int index;
} Vec3;

typedef struct Param {
    char pad_00[8];
    float size;
    float rate;
    float period;
} Param;

typedef struct Root {
    char pad_00[0x14];
    Param *param;
    char pad_18[0x0C];
    Vec3 vector;
} Root;

typedef struct Result {
    Vec3 vector;
    float scale;
    float rate;
    float size;
    char enabled;
} Result;

typedef struct Local {
    int flag;
} Local;

extern Result *func_09F6E8(Local *, Root *, int);

void func_07F060(Root *self)
{
    Local local;
    Result *result;
    Param *param = self->param;

    local.flag = -1;
    result = func_09F6E8(&local, self, 1);
    if (result != 0) {
        result->vector = self->vector;
        result->size = param->size;
        result->scale = 1.0f;
        result->rate = (param->rate * (1.0f / 25.0f)) / param->period;
        result->enabled = 1;
    }
}
