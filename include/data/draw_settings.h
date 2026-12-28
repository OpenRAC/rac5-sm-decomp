/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    u32 low;
    u32 high;
} BlendSetting;

typedef struct {
    s32 first;
    s32 second;
} DrawBlendPair;

typedef struct {
    u32 flags;
    void *matrix;
    f32 clamp[4];
    u8 color[4];
} PacketMaterial;

typedef struct {
    s32 segments;
    f32 inner;
} CircleShape;

typedef struct {
    s16 kind;
    s16 shadow_kind;
    s16 material;
    s16 shadow_material;
    s16 alpha;
    u16 shadow_alpha;
    u16 color;
    u16 shadow_color;
} AnimationTrailStyle;
