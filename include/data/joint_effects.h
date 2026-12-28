/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    EffectRange life;
    EffectRange size;
    u8 unk_10[4];
    u32 packed_color;
    EffectRange unk_18;
    EffectRange spin;
    f32 life_scale;
    f32 size_scale;
    u32 rgb;
    f32 alpha;
    f32 unk_38;
    f32 spin_scale;
} JointParticlePreset;
