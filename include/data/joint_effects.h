/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    ParticleRange life;
    ParticleRange size;
    u8 unk_10[4];
    u32 packed_color;
    ParticleRange unk_18;
    ParticleRange spin;
    f32 life_scale;
    f32 size_scale;
    u32 rgb;
    f32 alpha;
    f32 unk_38;
    f32 spin_scale;
} JointParticlePreset;
