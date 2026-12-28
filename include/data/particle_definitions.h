/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    s32 kind;
    f32 start_min;
    f32 start_max;
    f32 end_min;
    f32 end_max;
    u32 life_min;
    u32 life_max;
    u32 grow_min;
    u32 grow_max;
    f32 fade_part;
    u32 color;
    u32 flag;
    s32 index;
    u32 unk_34;
} BreakSurfaceParticle;

typedef struct {
    f32 radius;
    f32 size_min;
    f32 size_max;
    f32 speed_min;
    f32 speed_max;
    f32 gravity;
    u32 life_min;
    u32 life_max;
    f32 bounce;
    f32 friction;
    u32 color_min;
    u32 color_max;
    u16 columns;
    u16 rows;
    u32 unk_34;
} BurstParticleType;

typedef struct {
    f32 unk_00;
    s32 unk_04;
    f32 density;
    f32 unk_0C;
    f32 unk_10;
    u32 unk_14;
} TrailPathSettings;
