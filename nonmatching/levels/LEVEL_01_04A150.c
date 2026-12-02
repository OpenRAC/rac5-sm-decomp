/* USA LEVEL_01:0x04A150. Select and blend the movement animation. */
typedef struct {
    float low;
    float high;
    int animation;
    float times[3];
    int pair;
} MotionBand;

typedef struct {
    char pad00[8];
    float speed;
} Playback;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} MotionComponent;

typedef struct {
    char pad00[0x10];
    MotionComponent *motion;
} MotionDefinition;

typedef struct {
    char pad00[0x40];
    MotionDefinition *definition;
    char pad44[4];
    Playback *playback;
} MotionModel;

typedef struct {
    char pad00[0x100];
    short state;
    char pad102[0xB2];
    float move_x;
    float move_y;
    float move_z;
    char pad1C0[0xB0];
    float speed;
    char pad274[0xC0];
    MotionModel *secondary_model;
    char pad338[0x34];
    int animation;
    char pad370[0x22C];
    MotionModel *model;
} MotionActor;

extern int func_088BA8(void *playback);
extern int func_04DA70(MotionActor *actor, int animation, int extra, int immediate,
                       float blend, float phase);
extern float func_04A018(int previous, int next, int index, int pair,
                        MotionModel *model, const MotionBand *bands);
extern float sqrtf(float);

static inline float band_speed(float speed, const MotionBand *band)
{
    return 1.0f + (band->high / band->low - 1.0f) *
                  ((speed - band->low) / (band->high - band->low));
}

int func_04A150(MotionActor *actor, const MotionBand *bands,
                 int index, float upper, float lower)
{
    float speed;
    const MotionBand *band;

    if (actor->secondary_model && (actor->secondary_model->definition->motion->flags & 0x1000))
        speed = sqrtf(actor->move_x * actor->move_x + actor->move_z * actor->move_z);
    else
        speed = actor->speed;

    if (actor->state == 0x42)
        return 1;
    if (speed < lower)
        return 0;
    if (upper < speed)
        speed = upper;

    if (index >= 0) {
        band = &bands[index];
        if (actor->animation != band->animation) {
            actor->animation = band->animation;
            func_04DA70(actor, band->animation, 0, 1, 0.1f, 0.0f);
        } else if (!func_088BA8(actor->model->playback)) {
            if (band->low < speed)
                actor->model->playback->speed = band_speed(speed, band);
            else
                actor->model->playback->speed = (speed - band[-1].low) /
                                                (band->low - band[-1].low);
        }
        return 1;
    }

    for (index = 1; index < 3; index++) {
        float playback_speed;

        band = &bands[index];
        if (!(speed <= band->high))
            continue;
        if (band->low < speed) {
            if (actor->animation != band->animation) {
                float phase = func_04A018(actor->animation, band->animation, index,
                                         band->pair, actor->model, bands);
                actor->animation = band->animation;
                func_04DA70(actor, band->animation, 0, 1, 0.1f, phase);
            } else if (!func_088BA8(actor->model->playback)) {
                actor->model->playback->speed = band_speed(speed, band);
            }
        } else {
            playback_speed = (speed - band[-1].low) / (band->low - band[-1].low);
            if (actor->animation != band->animation) {
                float phase = func_04A018(actor->animation, band->animation, index,
                                         band->pair, actor->model, bands);
                actor->animation = band->animation;
                func_04DA70(actor, band->animation, 0, 1, 0.1f, phase);
            } else if (!func_088BA8(actor->model->playback)) {
                actor->model->playback->speed = playback_speed;
            }
        }
        return 1;
    }
    return 0;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 740 of 832 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Recover the movement-band record and resolve the two-float call to func_04DA70 from the original callers.
 */
