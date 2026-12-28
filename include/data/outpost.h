/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    u8 unk_00[44];
    f32 maximum;
    f32 minimum;
} OutpostFlashRange;

typedef struct {
    u8 unk_00[8];
    f32 width;
    f32 height;
    u8 unk_10[20];
} BombMarker;

typedef struct {
    u8 unk_00[4];
    f32 scale;
    u8 unk_08[32];
} PortalShape;

typedef struct {
    f32 stiffness;
    f32 damping;
    f32 limit;
} PathSpring;

typedef struct {
    f32 u;
    f32 v;
} OutpostUV;

typedef struct {
    f32 side;
    f32 ahead;
} SparkOffset;

typedef struct {
    u16 width;
    u16 height;
} MirrorSize;

typedef struct {
    void *layer;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06[2];
} MirrorLayerSlot;

typedef struct {
    void *object;
} OutpostObjectSlot;

typedef struct {
    PathSpring spring;
    u8 unk_0C[4];
} HeadingSpringSettings;
