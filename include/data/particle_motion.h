/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    MotionSpring speed_spring;
    f32 unk_0C[3];
    f32 target_speed;
    u32 unk_1C[8];
    s32 animation;
} AgentSteering;

typedef struct {
    f32 unk_00[6];
    f32 speed;
    f32 gravity;
    f32 height;
} CrabMotion;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 angle;
    s32 spin_min;
    s32 spin_max;
    s32 life_min;
    s32 life_max;
    f32 fade;
    u32 color_a;
    u32 color_b;
    f32 density;
    f32 drag;
} BoneTrailSettings;

typedef struct {
    u32 color_a;
    u32 color_b;
    f32 chance;
    f32 speed;
    s32 life_min;
    s32 life_max;
    s32 spin_min;
    s32 spin_max;
    f32 size_min;
    f32 size_max;
    f32 end_min;
    f32 end_max;
    f32 angle;
    u32 unk_34;
} BoneSparkSettings;
