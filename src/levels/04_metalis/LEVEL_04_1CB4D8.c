/* RAC5 role
 * Symbol: func_1CB4D8
 * Name: UpdateTieManipulator
 * Kind: descriptive
 * Subsystem: Level geometry / Manipulators
 * Confidence: high
 * Behavior: Update callback of a level geometry manipulator. For each part
 *   it applies the enabled rotations about the three axes, sets the
 *   translation to the stored origin plus a wave offset per axis, and
 *   multiplies the matrix by a scale matrix. It then advances the three wave
 *   phases, wrapped to the range -1 to 1, and advances the pulse clock, which
 *   switches the uniform scale between two values and restarts at 0.
 * Evidence: The body is the update slot of TieManipulator. func_12FC58,
 *   func_12FCE8 and func_12FD78 build the axis rotations, func_1CADB8
 *   evaluates the wave from an amplitude, a phase and a waveform value, and
 *   func_1310E8 multiplies matrices. The meaning of the waveform value is
 *   still unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1CB4D8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1CB4D8 */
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

extern void func_12FC58(Matrix *, float);
extern void func_12FCE8(Matrix *, float);
extern void func_12FD78(Matrix *, float);
extern void func_1310E8(Matrix *, Matrix *, Matrix *);
extern float func_1CADB8(float, float, float);

static __inline__ float wrap_phase(float phase)
{
    if (phase > 1.0f)
        return phase - 1.0f;
    if (phase < -1.0f)
        return phase + 1.0f;
    return phase;
}

static __inline__ void set_scale(Manipulator *data, float scale)
{
    data->scale_matrix.m[0][0] = scale;
    data->scale_matrix.m[1][1] = scale;
    data->scale_matrix.m[2][2] = scale;
}

void func_1CB4D8(Object *object)
{
    Manipulator *data = object->data;
    Matrix rotation;
    unsigned int i;
    float phase, displacement;
    float next_scale;

    for (i = 0; i < data->part_count; ++i) {
        if (data->enabled[0] != 0.0f) {
            func_12FC58(&rotation, data->angles[0]);
            func_1310E8(data->parts[i], &rotation, data->parts[i]);
        }
        if (data->enabled[1] != 0.0f) {
            func_12FCE8(&rotation, data->angles[1]);
            func_1310E8(data->parts[i], &rotation, data->parts[i]);
        }
        if (data->enabled[2] != 0.0f) {
            func_12FD78(&rotation, data->angles[2]);
            func_1310E8(data->parts[i], &rotation, data->parts[i]);
        }

        phase = wrap_phase(data->phases[0] + data->phase_offsets[0][i]);
        displacement = func_1CADB8(data->amplitudes[0], phase, data->waveform);
        data->parts[i]->m[3][0] = data->origins[0][i] + displacement;

        phase = wrap_phase(data->phases[1] + data->phase_offsets[1][i]);
        displacement = func_1CADB8(data->amplitudes[1], phase, data->waveform);
        data->parts[i]->m[3][1] = data->origins[1][i] + displacement;

        phase = wrap_phase(data->phases[2] + data->phase_offsets[2][i]);
        displacement = func_1CADB8(data->amplitudes[2], phase, data->waveform);
        data->parts[i]->m[3][2] = data->origins[2][i] + displacement;
        func_1310E8(data->parts[i], data->parts[i], &data->scale_matrix);
    }

    data->phases[0] = wrap_phase(data->phases[0] + data->phase_step);
    data->phases[1] = wrap_phase(data->phases[1] + data->phase_step);
    data->phases[2] = wrap_phase(data->phases[2] + data->phase_step);

    data->scale_clock += data->scale_step;
    if (data->scale_limit - 1.0f <= data->scale_clock) {
        next_scale = data->scale_step + 1.0f;
        if (data->scale_matrix.m[0][0] == next_scale)
            set_scale(data, data->alternate_scale);
        else
            set_scale(data, next_scale);
        data->scale_clock = 0.0f;
    }
}
