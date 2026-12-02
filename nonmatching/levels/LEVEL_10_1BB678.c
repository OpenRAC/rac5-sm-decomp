/* USA LEVEL_10.REL at 0x1BB678. pinned linked 904/916 bytes.
 * 207 differing words. First difference at +0x24.
 * Test scalar rounding and lane scheduling against accepted packed-color interpolation routines.
 */

typedef struct { float x, y, z, w; } Vec4;
typedef struct { Vec4 x, y, z, translation; } Matrix;
typedef struct {
    unsigned int end_color;
    unsigned int start_color;
    float end_scale;
    float start_scale;
    float end_height;
    float start_height;
    float duration;
} Params;
typedef struct {
    Matrix placement;
    const Params *params;
} State;
typedef struct {
    Matrix model;
    char pad40[0x18];
    State *state;
    char pad5C[0xC];
    unsigned int color;
    char pad6C[4];
    float remaining;
} ShockWave;

extern void func_07CCA0(ShockWave *object, int notify);
extern void func_124488(float *x, float *y, float *z,
                                          float sx, float sy, float sz);
extern void func_123238(Matrix *dst, Matrix *local, Matrix *parent);

void func_1BB678(ShockWave *object)
{
    State *state;
    const Params *params;
    float unit = 1.0f;
    float zero = 0.0f;
    float fraction;
    float weight;
    float other;
    unsigned int start, end;
    unsigned int r, g, b, a;
    float scale, height;
    Matrix transform;

    object->remaining -= 1.0f;
    if (object->remaining <= 0.0f) {
        func_07CCA0(object, 1);
        return;
    }

    state = object->state;
    fraction = object->remaining / state->params->duration;
    weight = *(fraction < zero ? &zero : fraction > unit ? &unit : &fraction);
    other = 1.0f - weight;
    params = state->params;
    start = params->start_color;
    end = params->end_color;
    r = (int)((float)(start & 0xFF) * other + (float)(end & 0xFF) * weight);
    g = (int)((float)((start >> 8) & 0xFF) * other + (float)((end >> 8) & 0xFF) * weight);
    b = (int)((float)((start >> 16) & 0xFF) * other + (float)((end >> 16) & 0xFF) * weight);
    a = (int)((float)((start >> 24) & 0xFF) * other + (float)((end >> 24) & 0xFF) * weight);
    object->color = (a << 24) | (b << 16) | (g << 8) | r;

    params = state->params;
    scale = params->start_scale + (params->end_scale - params->start_scale) * weight;
    height = params->start_height + (params->end_height - params->start_height) * weight;
    func_124488(&transform.x.x, &transform.y.x, &transform.z.x,
                                   height, scale / 0.1f, height);
    transform.z.w = 0.0f;
    transform.y.w = 0.0f;
    transform.x.w = 0.0f;
    transform.translation.x = 0.0f;
    transform.translation.w = 1.0f;
    transform.translation.y = 0.0f;
    transform.translation.z = 0.0f;
    func_123238(&object->model, &transform, &state->placement);
}
