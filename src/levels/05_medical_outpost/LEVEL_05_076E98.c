typedef struct CameraRecord CameraRecord;
typedef struct Actor Actor;
typedef struct EffectShape EffectShape;
typedef struct EffectTiming EffectTiming;

typedef struct {
    Actor *actor;
    unsigned char reserved_04[8];
    const EffectShape *shape;
    const EffectTiming *timing;
    unsigned int firstColor;
    unsigned int secondColor;
} EffectRecord;

extern void func_076230(CameraRecord *camera, EffectRecord *effect,
                        const EffectShape *shape, const EffectTiming *timing,
                        unsigned int firstColor, unsigned int secondColor);

void func_076E98(CameraRecord *camera, EffectRecord *effect)
{
    func_076230(camera, effect, effect->shape, effect->timing,
                effect->firstColor, effect->secondColor);
}
