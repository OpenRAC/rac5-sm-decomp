/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    Matrix matrix;
    u8 unk_40[8];
} ObjectDrawMatrix;

typedef struct {
    f32 limit;
    u8 unk_04[12];
} ShrubRange;

typedef struct {
    Vec3 position;
    u8 unk_0C[4];
} ShadowTarget;

typedef struct {
    Vec4 color;
    u8 unk_10[4];
} LightColorBlock;

typedef struct {
    f32 weight;
    u8 unk_04[12];
} ShadowBlend;

typedef struct {
    f32 elapsed;
    u8 unk_04[16];
} BlurClock;

typedef struct {
    u32 words[4];
} DrawQuadword;

typedef struct {
    DrawQuadword mode;
    u8 unk_10[4];
} QuadModePacket;

typedef struct {
    void *particle;
    u8 unk_04[48];
} ParticleUpdateState;

typedef struct {
    void *transform;
    u8 unk_04[24];
} LightTransformState;

typedef struct {
    void *views[3];
} MapViewRow;
