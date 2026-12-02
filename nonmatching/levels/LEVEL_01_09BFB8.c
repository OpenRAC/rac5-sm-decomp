/*
 * USA LEVEL_01:0x09BFB8, 72 bytes. Queued draw callback for a position and
 * four float parameters. The draw context is passed separately from the record.
 *
 * The pinned -O2 -G0 trial schedules the active-pool mask store in the call
 * delay slot. The first differing word is at +0x0C. Revisit after identifying
 * how the original scheduler kept the store before the argument loads and
 * establishing the local call binding for each placement.
 */
typedef struct {
    unsigned char unknown_00[0xE0];
    unsigned int pool_index;
} ParticleDrawContext;

typedef struct {
    float x;
    float y;
    float z;
} ParticlePosition;

typedef struct {
    ParticlePosition position;
    unsigned int flags;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    unsigned int color;
    int depth_bias;
} ParticleRecord;

extern unsigned int D_001F6474;

extern void func_09B4A8(const ParticleDrawContext *context, const ParticlePosition *position,
                       unsigned int flags, float f_18, float f_1C, unsigned int color,
                       float f_10, float f_14, int depth_bias);

void func_09BFB8(const ParticleDrawContext *context, const ParticleRecord *record)
{
    D_001F6474 = 1u << context->pool_index;
    func_09B4A8(context, &record->position, record->flags, record->f_18, record->f_1C,
                record->color, record->f_10, record->f_14, record->depth_bias);
}
