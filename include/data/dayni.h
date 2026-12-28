/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    Vec3 points[4];
    u8 unk_30[120];
} TrapPoints;

typedef struct {
    u32 index;
    f32 scale;
    u8 unk_08[8];
} CornPoolSlot;

typedef struct {
    f32 threshold;
    f32 scale;
} TimeScale;

typedef struct {
    TimeScale entries[3];
    u8 unk_18[120];
} ShortTimeCurve;
