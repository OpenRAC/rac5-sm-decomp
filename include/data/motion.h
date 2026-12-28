/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    f32 stiffness;
    f32 damping;
    f32 limit;
} TurnSpring;

typedef struct {
    TurnSpring spring;
    u8 unk_0C[24];
} TurnBlock;

typedef struct {
    TurnSpring spring;
    u8 unk_0C[28];
} DirectionBlock;

typedef struct {
    f32 speed;
    f32 turn;
    f32 range;
    f32 slow;
    u8 unk_10[32];
} NurseMotion;

typedef struct {
    f32 speed[3];
    f32 turn[9];
} HeadMovement;

typedef struct {
    f32 speed[3];
    f32 turn[3];
    u8 unk_18[24];
} PathMotion;

typedef struct {
    f32 step[3];
    f32 turn[3];
    f32 unk_18;
    u8 unk_1C[20];
} FarmerPath;

typedef struct {
    f32 max_speed;
    f32 max_reverse;
    f32 unk_08;
    f32 acceleration;
    f32 reverse;
    f32 brake;
    f32 drag;
    f32 decay;
    u8 unk_20[16];
} DriveSettings;

typedef struct {
    u8 animation;
    u8 unk_01[2];
    u8 blend;
} MotionBytes;

typedef struct {
    Vec3 xyz;
    u8 unk_0C[4];
} AlignedPoint;

typedef struct {
    f32 x;
    f32 y;
} PlanePair;

typedef struct {
    f32 right;
    f32 forward;
} AttachmentOffset;
