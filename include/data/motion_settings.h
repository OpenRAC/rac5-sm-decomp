/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    f32 stiffness;
    f32 damping;
    f32 limit;
} SwingSpring;

typedef struct {
    SwingSpring spring;
    u8 pad_0C[4];
} PaddedSpring;

typedef struct {
    Vec3 vector;
    u8 pad_0C[4];
} PaddedDirection;

typedef struct {
    f32 x;
    f32 y;
} PlanarPoint;

typedef struct {
    Vec3 row[3];
} BasisRows;

typedef struct {
    s32 unk_00[3];
} MotionDescriptor;

typedef struct {
    s32 key;
    s32 unk_04;
} TrackLookup;

typedef struct {
    u32 variant_id;
    u32 unk_04;
    f32 raised_y;
    u32 unk_0C[3];
    u8 only_unraised;
    u8 unk_19[3];
    u32 alternate_sound;
    u32 primary_sound;
    u32 stop_sound;
    u32 unk_28[3];
    u32 region_flags;
    u32 unk_38;
} CrankedVariant;

typedef struct {
    s32 id;
    f32 gain;
    f32 minimum;
    f32 maximum;
    f32 falloff;
    f32 step;
} PositionalSoundRow;
