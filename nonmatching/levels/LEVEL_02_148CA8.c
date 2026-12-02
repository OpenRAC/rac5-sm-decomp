/* USA LEVEL_02.REL 0x148CA8, 380-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 372 bytes, 75 differing words, first at +0x10.
 * The mode dispatch and register saves diverge. LEVEL_10 needs its own
 * packed local bindings.
 * To reopen, confirm the camera setter interfaces and mode-dispatch
 * source form, then link with the two equivalent class bindings.
 */

typedef struct {
    float x, y, z, w;
} Vector;

typedef struct {
    void *area;
    float tilt, distance, height, zoom;
} State;

typedef struct {
    char pad[0x30];
    Vector position;
    char gap[5];
    unsigned char mode;
    char gap2[0xe];
    State *state;
    char gap3[0x18];
    float wait;
} Object;

extern Object D_0024C650;
extern int func_08B060(void *area, Vector *position);
extern void func_0033D0(float a, float b);
extern void func_0036E8(int first, int second, float amount, float weight);
extern void func_003718(int first, int second, float amount, float weight);
extern void func_003838(int first, int second, float amount, float weight);
extern void func_003888(void *first, void *second, float amount, float weight);

void func_148CA8(Object *object)
{
    State *state = object->state;
    Vector position;

    switch (object->mode) {
    case 0:
        if (func_08B060(state->area, &D_0024C650.position))
            object->mode = 1;
        break;
    case 1:
        position.x = D_0024C650.position.x;
        position.y = D_0024C650.position.y;
        position.z = D_0024C650.position.z;
        position.w = D_0024C650.position.w;
        func_0033D0(0.0f, 0.0f);
        func_0036E8(10, 0, state->distance, 0.7000000476837158f);
        func_003718(10, 0, state->height, 0.7000000476837158f);
        func_003838(10, 0, state->tilt, 0.7000000476837158f);
        func_003888((void *)10, 0, state->zoom, 0.7000000476837158f);
        if (!func_08B060(state->area, &position)) {
            object->mode = 2;
            object->wait = 10.000199317932129f;
        }
        break;
    case 2:
        object->wait -= 1.0f;
        if (object->wait <= 0.0f)
            object->mode = 0;
        break;
    }
}
