/* RAC5 role
 * Symbol: func_1CD070
 * Name: ActivateTieManipulator
 * Kind: descriptive
 * Subsystem: Level geometry / Manipulators
 * Confidence: high
 * Behavior: Prepares an object that moves up to eight parts of the level
 *   geometry. It turns the stored part offsets into addresses, claims each
 *   part, converts the phase percentages to fractions between 0 and 1, saves
 *   the original position of every part and moves it to its place on the wave.
 *   Then it converts the rotation speeds from degrees per second to radians
 *   per frame and derives the phase step from the largest amplitude and the
 *   wave time, and the scale step from the scale limit and its time. It
 *   returns 0 when there is no part and 1 otherwise.
 * Evidence: The class callback table names this slot
 *   TieManipulator::activate, and LEVEL_01:1B8618 is the update of the same
 *   class with the same data record. The factors 1/30, 3.1415927 and 180 show
 *   the speed conversion. D_0021F414 is the base added to the offsets and
 *   func_1CCFE8 evaluates the wave.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1CD070; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1CD070 */
typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    int part_offsets[8];
    float degrees[3];
    float angles[3];
    float amplitudes[3];
    float phases[3];
    float wave_time;
    float phase_step;
    float shape;
    float waveform;
    float scale_time;
    float scale_step;
    float scale_limit;
    float scale_clock;
    float percents[3][8];
    float phase_offsets[3][8];
    float origins[3][8];
    Matrix *parts[8];
    Matrix scale_matrix;
    float setting_1F0;
    float setting_1F4;
    float alternate_scale;
    unsigned int part_count;
} Manipulator;

typedef struct {
    char pad_00[0x54];
    Manipulator *data;
    char pad_58[0x1E];
    unsigned char setting_76;
    unsigned char setting_77;
} Object;

extern int D_0021F414;

extern float fabsf(float x);
extern void func_0844B0(Matrix *part);
extern float func_1CCFE8(float amplitude, float phase, float waveform);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ float ClampUnit(const float *value)
{
    float low = 0.0f;
    float high = 1.0f;

    return *Clamp(value, &low, &high);
}

static __inline__ float ClampPercent(float value)
{
    float fraction = value * 0.01f;
    float low = 0.0f;
    float high = 1.0f;

    return *Clamp(&fraction, &low, &high);
}

static __inline__ float WrapPhase(float phase)
{
    if (phase > 1.0f)
        return phase - 1.0f;
    if (phase < -1.0f)
        return phase + 1.0f;
    return phase;
}

static __inline__ void SetScale(Manipulator *data, float scale)
{
    data->scale_matrix.m[0][0] = scale;
    data->scale_matrix.m[1][1] = scale;
    data->scale_matrix.m[2][2] = scale;
}

static __inline__ float Abs(const float *value)
{
    return fabsf(*value);
}

static __inline__ float AtLeast(const float *value, float least)
{
    return *Max(&least, value);
}

static __inline__ void Relocate(int *offset)
{
    if (*offset)
        *offset = D_0021F414 + *offset;
}

int func_1CD070(Object *object)
{
    Manipulator *data = object->data;
    int found = 0;
    unsigned int i;
    float largest;
    float step;
    float duration;

    data->waveform = ClampUnit(&data->shape);
    for (i = 0; i < 8; i++) {
        Relocate(&data->part_offsets[i]);
        if (data->part_offsets[i]) {
            float phase, displacement;

            found = 1;
            func_0844B0((Matrix *)data->part_offsets[i]);
            if (data->percents[0][i] != 0.0f)
                data->phase_offsets[0][data->part_count] = ClampPercent(data->percents[0][i]);
            if (data->percents[1][i] != 0.0f)
                data->phase_offsets[1][data->part_count] = ClampPercent(data->percents[1][i]);
            if (data->percents[2][i] != 0.0f)
                data->phase_offsets[2][data->part_count] = ClampPercent(data->percents[2][i]);
            data->parts[data->part_count] = (Matrix *)data->part_offsets[i];
            data->origins[0][data->part_count] = data->parts[data->part_count]->m[3][0];
            data->origins[1][data->part_count] = data->parts[data->part_count]->m[3][1];
            data->origins[2][data->part_count] = data->parts[data->part_count]->m[3][2];

            phase = WrapPhase(data->phases[0] + data->phase_offsets[0][i]);
            displacement = func_1CCFE8(data->amplitudes[0], phase, data->waveform);
            data->parts[data->part_count]->m[3][0] = data->origins[0][i] + displacement;

            phase = WrapPhase(data->phases[1] + data->phase_offsets[1][i]);
            displacement = func_1CCFE8(data->amplitudes[1], phase, data->waveform);
            data->parts[data->part_count]->m[3][1] = data->origins[1][i] + displacement;

            phase = WrapPhase(data->phases[2] + data->phase_offsets[2][i]);
            displacement = func_1CCFE8(data->amplitudes[2], phase, data->waveform);
            data->parts[data->part_count]->m[3][2] = data->origins[2][i] + displacement;
            data->part_count++;
        }
    }
    if (!found)
        return 0;
    data->angles[0] = data->degrees[0] * (1.0f / 30.0f) * 3.1415927f / 180.0f;
    data->angles[1] = data->degrees[1] * (1.0f / 30.0f) * 3.1415927f / 180.0f;
    data->angles[2] = data->degrees[2] * (1.0f / 30.0f) * 3.1415927f / 180.0f;
    {
        float x = Abs(&data->amplitudes[0]);
        float y = Abs(&data->amplitudes[1]);
        float z;

        largest = *Max(&x, &y);
        z = Abs(&data->amplitudes[2]);
        largest = *Max(&largest, &z);
    }
    duration = AtLeast(&data->wave_time, 0.01f);
    duration *= 1.0f / 30.0f;
    step = largest / duration;
    if (step != 0.0f)
        data->phase_step = 0.5f / step;
    duration = AtLeast(&data->scale_time, 0.0001f);
    duration *= 1.0f / 30.0f;
    step = (data->scale_limit - 1.0f) / duration;
    if (step != 0.0f)
        data->scale_step = 0.5f / step;
    SetScale(data, data->scale_step + 1.0f);
    data->alternate_scale = 1.0f / (data->scale_step + 1.0f);
    object->setting_77 = data->setting_1F0;
    object->setting_76 = data->setting_1F4;
    return 1;
}
