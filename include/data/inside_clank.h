/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    f32 height;
    f32 radius;
    f32 unk_08;
    f32 unk_0C;
    f32 gravity;
} FallTuning;

typedef struct {
    Vec3 position;
    u8 unk_0C[12];
} LightPosition;

typedef struct {
    u8 unk_00[4];
    f32 appear;
    f32 vanish;
    u8 unk_0C[16];
} AppearanceTiming;
