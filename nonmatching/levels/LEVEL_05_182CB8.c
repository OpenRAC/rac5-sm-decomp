/* USA LEVEL_05.REL 0x182CB8, 248 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * 80/248 bytes, 61 differing words, first word +0x0.
 * Explain the trailing ballistic projection whose result is written only to the local frame before return.
 */
typedef struct {
    float position[3];
    float velocity[3];
    float time;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[0x14];
    unsigned int timer;
} Obj;

typedef struct {
    char pad00[0x30];
    float position[3];
} Reference;

extern Reference D_220E40;

void func_182CB8(Obj *obj)
{
    State *state = obj->state;
    float x = D_220E40.position[0];
    float z = D_220E40.position[2];
    float negative_time;

    state->velocity[1] = 0.0f;
    negative_time = -state->time;
    state->velocity[0] = (state->position[0] - x) / negative_time;
    state->velocity[2] = (state->position[2] - z) / negative_time;
    obj->mode = 2;
    obj->timer = 0;
}
