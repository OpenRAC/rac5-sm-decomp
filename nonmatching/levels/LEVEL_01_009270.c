/* LEVEL_01.REL:0x009270, gnu-ee-trial-divpad-blockmove / gnu-ee-trial.
 * Linked size is 792 bytes. Retail size is 824 bytes. The first differing word is at +0x18.
 * Prove matrix copy alignment and the copy and division lowering against the measured route.
 */
typedef struct {
    float values[12];
} CameraSample __attribute__((aligned(16)));

struct CameraHistory {
    char pad000[0x40];
    unsigned long long flags;
    char pad048[0xD0 - 0x48];
    float time_step;
    char pad0D4[0x380 - 0xD4];
    CameraSample current;
    float delta[6];
    char pad3D8[8];
    char interpolator[0x4A0 - 0x3E0];
    float progress;
    float velocity;
    float initial_progress;
    char pad4AC[4];
    CameraSample samples[128];
    int first;
    int count;
};

extern struct CameraHistory *D_001EF254;
extern float D_0022BB70[4];

extern void func_008330(void *interpolator, CameraSample *first,
                        CameraSample *second, float scale);
extern float func_008558(void *interpolator, CameraSample *samples,
                         int first, int count, float scale);
extern int func_008BB0(CameraSample *out, void *interpolator,
                       CameraSample *samples, int first, int count,
                       float progress, float scale);

#define HISTORY_SEEDED(camera) ((unsigned char)((camera)->flags >> 7) & 1)

void func_009270(void)
{
    struct CameraHistory *camera = D_001EF254;
    CameraSample previous;
    float scale, requested, progress, velocity, advance;
    int first_sample;

    if (camera->count < 2) {
        camera->current = camera->samples[camera->first];
        D_001EF254->delta[0] = 0.0f;
        D_001EF254->delta[1] = 0.0f;
        D_001EF254->delta[2] = 0.0f;
        D_001EF254->delta[3] = 0.0f;
        D_001EF254->delta[4] = 0.0f;
        D_001EF254->delta[5] = 0.0f;
        return;
    }

    previous = camera->current;
    scale = 1.0f / (camera->time_step * 0.09749794f);
    if (HISTORY_SEEDED(camera)) {
        int first = camera->first;

        func_008330(camera->interpolator, &camera->samples[first],
                    &camera->samples[(first + 1) & 0x7F], scale);
        D_001EF254->progress = D_001EF254->initial_progress;
        D_001EF254->velocity = 0.0f;
    }

    camera = D_001EF254;
    requested = func_008558(camera->interpolator, camera->samples,
                            camera->first, camera->count, scale);
    D_001EF254->progress = requested;
    camera = D_001EF254;
    progress = camera->progress;
    velocity = camera->velocity;
    camera->velocity = D_0022BB70[2] * progress + D_0022BB70[3] * velocity;
    camera->progress = D_0022BB70[0] * progress + D_0022BB70[1] * velocity;

    camera = D_001EF254;
    if (camera->progress < 0.0f) {
        camera->progress = camera->initial_progress;
        camera->velocity = 0.0f;
    }

    if (requested > 0.0f) {
        float range = requested - 0.0f;
        float change = (requested - D_001EF254->progress) * (range * 0.01f + 1.0f);

        advance = (change + range - __builtin_fabsf(range - change)) * 0.5f;
    } else {
        advance = requested - D_001EF254->progress;
    }
    advance = (advance + 0.01f + __builtin_fabsf(0.01f - advance)) * 0.5f;

    camera = D_001EF254;
    first_sample = func_008BB0(&camera->current, camera->interpolator,
                                camera->samples, camera->first, camera->count,
                                advance, scale);
    D_001EF254->count -= first_sample - D_001EF254->first;
    D_001EF254->first = first_sample & 0x7F;
    camera = D_001EF254;
    camera->flags = (camera->flags & ~0x80ULL) |
                    ((unsigned long long)(camera->count < 2) << 7);

    D_001EF254->delta[0] = D_001EF254->current.values[4] - previous.values[4];
    D_001EF254->delta[1] = D_001EF254->current.values[5] - previous.values[5];
    D_001EF254->delta[2] = D_001EF254->current.values[6] - previous.values[6];
    D_001EF254->delta[3] = D_001EF254->current.values[7] - previous.values[7];
    D_001EF254->delta[4] = D_001EF254->current.values[8] - previous.values[8];
    D_001EF254->delta[5] = D_001EF254->current.values[9] - previous.values[9];
}
