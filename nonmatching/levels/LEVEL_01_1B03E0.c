/* USA LEVEL_01.REL:1B03E0. Retained C reconstruction.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * 544 of 648 bytes, 158 differing words. First byte at +0x0.
 * Reopen when the class-table producer and dispatcher establish the complete
 * callback signature and path-record layout.
 */

typedef struct { float x, y, z, w; } Vec;

typedef struct {
    char pad_00[4];
    const Vec *points;
    int count;
} Path;

typedef struct {
    Vec direction;
    void *trigger;
    Path *path;
    float angle;
} ControllerState;

typedef struct {
    char pad_00[0x20];
    Vec axis;
    char pad_30[0x15];
    unsigned char state, initial_state;
    char pad_47[0xd];
    ControllerState *data;
} Controller;

extern int D_001F47BC;
extern int D_001F47C0;
extern unsigned char *D_00206D94;
extern unsigned int D_00297E78;
extern int func_102680(unsigned int id);
extern int func_12A068(unsigned int id);
extern float sqrtf(float value);
extern float atan2f(float y, float x);
extern float fmodf(float value, float divisor);

int func_1B03E0(Controller *controller)
{
    ControllerState *state = controller->data;
    const Vec *points;
    float length, angle;
    unsigned char initial_state;

    if (state->path == 0)
        return 0;
    state->path = (Path *)(D_00206D94 + (unsigned int)state->path);
    if (state->path->count == 0)
        return 0;
    if (state->trigger == 0)
        return 0;
    state->trigger = D_00206D94 + (unsigned int)state->trigger;

    points = state->path->points;
    state->direction.y = 0.0f;
    state->direction.x = points[1].x - points[0].x;
    points = state->path->points;
    state->direction.z = points[1].z - points[0].z;
    length = state->direction.x * state->direction.x
           + state->direction.y + state->direction.z * state->direction.z;
    if (!(length < 2.3841858e-7f)) {
        float inverse = 1.0f / sqrtf(length);
        state->direction.x *= inverse;
        state->direction.z *= inverse;
        state->direction.y *= inverse;
    }

    angle = fmodf(atan2f(controller->axis.z, controller->axis.x) + 3.1415927f, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (3.1415927f <= angle)
        angle -= 6.2831855f;
    state->angle = angle;

    initial_state = controller->state;
    controller->state = 0;
    controller->initial_state = initial_state;

    if (D_001F47BC == -1 && initial_state == 1) {
        D_001F47BC = func_102680((D_00297E78 << 16) | 0xc00010c1u);
        D_001F47C0 = func_12A068(0x56a4062eu);
    }
    if (controller->initial_state == 2)
        D_001F47C0 = func_12A068(0x27d0ab9eu);
    return 1;
}
