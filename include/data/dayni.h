/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    Vec3 points[4];
    ResourceNames resources;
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
    ResourceNames resources;
} ShortTimeCurve;

typedef struct {
    s32 *list;
    u32 count;
} BossSlotList;

typedef struct {
    s32 index;
    f32 transform[12];
    f32 scale;
    f32 unk_38;
} CornTransform;

typedef struct {
    s32 slots[3];
    u8 unk_0C[4];
} BossPhaseSlotsThree;

typedef struct {
    s32 slots[5];
    u8 unk_14[4];
} BossPhaseSlotsFive;

typedef struct {
    s32 slots[7];
    u8 unk_1C[132];
} BossPhaseSlotsSeven;

typedef struct {
    s32 type;
    f32 parameters[9];
} AnimatedPieceShape;

typedef struct {
    u8 count;
    u8 unk_01[3];
    AnimatedPieceShape *items;
} AnimatedPieceShapes;

typedef struct {
    u8 unk_00[16];
    AnimatedPieceShapes *shape_list;
    s32 mesh;
    u8 unk_18[28];
} AnimatedPieceModel;

typedef struct {
    u32 unk_00;
    AnimatedPieceModel *model;
    u32 unk_08[2];
    ObjectClass *descriptor;
    void *handlers[4];
} AnimatedPieceClass;
