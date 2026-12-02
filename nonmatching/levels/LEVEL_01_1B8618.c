/* USA LEVEL_01.REL [0x1B8618, 0x1B89BC), TieManipulator update.
 * Pinned GNU EE -O2 -G0 links 908 of 932 bytes in Pokitaru, with 80
 * differing words from +0x08. The division-padding profile links the
 * same size with 75 differing words from +0x234.
 * Reopen with evidence for the transform temporary and the phase and
 * scale operands kept live across the calls. */
typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    char pad_00[0x20];
    float enabled[3];
    float angles[3];
    float amplitudes[3];
    float phases[3];
    char pad_50[4];
    float phase_step;
    char pad_58[4];
    float waveform;
    char pad_60[4];
    float scale_step;
    float scale_limit;
    float scale_clock;
    char pad_70[0x60];
    float phase_offsets[3][8];
    float origins[3][8];
    Matrix *parts[8];
    Matrix scale_matrix;
    char pad_1F0[8];
    float alternate_scale;
    unsigned int part_count;
} Manipulator;

typedef struct {
    char pad_00[0x54];
    Manipulator *data;
} Object;

extern void func_123DF0(Matrix *, float);
extern void func_123E80(Matrix *, float);
extern void func_123F10(Matrix *, float);
extern void func_125128(Matrix *, Matrix *, Matrix *);
extern float func_1B7EF8(float, float, float);

static __inline__ float wrap_phase(float phase)
{
    if (phase > 1.0f)
        return phase - 1.0f;
    if (phase < -1.0f)
        return phase + 1.0f;
    return phase;
}

void func_1B8618(Object *object)
{
    Manipulator *data = object->data;
    Matrix rotation;
    unsigned int i;
    float phase, displacement;
    float next_scale;

    for (i = 0; i < data->part_count; ++i) {
        if (data->enabled[0] != 0.0f) {
            func_123DF0(&rotation, data->angles[0]);
            func_125128(data->parts[i], &rotation, data->parts[i]);
        }
        if (data->enabled[1] != 0.0f) {
            func_123E80(&rotation, data->angles[1]);
            func_125128(data->parts[i], &rotation, data->parts[i]);
        }
        if (data->enabled[2] != 0.0f) {
            func_123F10(&rotation, data->angles[2]);
            func_125128(data->parts[i], &rotation, data->parts[i]);
        }

        phase = wrap_phase(data->phases[0] + data->phase_offsets[0][i]);
        displacement = func_1B7EF8(data->amplitudes[0], phase, data->waveform);
        data->parts[i]->m[3][0] = data->origins[0][i] + displacement;

        phase = wrap_phase(data->phases[1] + data->phase_offsets[1][i]);
        displacement = func_1B7EF8(data->amplitudes[1], phase, data->waveform);
        data->parts[i]->m[3][1] = data->origins[1][i] + displacement;

        phase = wrap_phase(data->phases[2] + data->phase_offsets[2][i]);
        displacement = func_1B7EF8(data->amplitudes[2], phase, data->waveform);
        data->parts[i]->m[3][2] = data->origins[2][i] + displacement;
        func_125128(data->parts[i], data->parts[i], &data->scale_matrix);
    }

    data->phases[0] = wrap_phase(data->phases[0] + data->phase_step);
    data->phases[1] = wrap_phase(data->phases[1] + data->phase_step);
    data->phases[2] = wrap_phase(data->phases[2] + data->phase_step);

    data->scale_clock += data->scale_step;
    if (data->scale_limit - 1.0f <= data->scale_clock) {
        next_scale = data->scale_step + 1.0f;
        if (data->scale_matrix.m[0][0] == next_scale)
            next_scale = data->alternate_scale;
        data->scale_matrix.m[2][2] = next_scale;
        data->scale_matrix.m[0][0] = next_scale;
        data->scale_matrix.m[1][1] = next_scale;
        data->scale_clock = 0.0f;
    }
}
