/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    f32 stiffness;
    f32 damping;
    f32 limit;
} MotionSpring;

typedef struct {
    u8 walk;
    u8 run;
    u8 stop;
    u8 turn;
} RobotGait;

typedef struct {
    f32 speed[3];
    f32 turn[9];
} RobotHeadTuning;

typedef struct {
    u32 key;
    f32 speed;
    f32 limit;
    MotionSpring spring;
} MovingPropProfile;

typedef struct {
    MotionSpring speed;
    MotionSpring turn;
    f32 target;
    f32 unk_1C[5];
} RazorbackTuning;

typedef struct {
    f32 forward_scale[2];
    ResourceNames resources;
} ContactMarkData;

typedef struct {
    MotionSpring move;
    MotionSpring turn;
    f32 speed;
    f32 slow;
    u8 unk_20[16];
} RobotTorsoTuning;

typedef struct {
    f32 limit;
    u8 unk_04[16];
} StatueTravelData;

typedef struct {
    MovingPropProfile profile;
    ResourceNames resources;
} MovingPropData;

typedef struct {
    FlightHandling controls;
    f32 unk_34;
} AlternateFlightHandling;

typedef struct {
    MotionSpring speed_spring;
    MotionSpring turn_spring;
    f32 speed;
    f32 reach;
} TravelSettings;

typedef struct {
    CrabMotion motion;
    f32 drop;
    f32 limit;
} CrabTravel;

typedef struct {
    CloneSteering steering;
    u32 unk_1C;
    f32 jump;
    f32 drop;
} CloneMovement;

typedef struct {
    MotionSpring spring;
    u8 unk_0C[12];
    f32 target;
} SurfaceMotion;

typedef struct {
    MotionSpring spring;
    u8 unk_0C[124];
} SpringBlock;

typedef struct {
    Vec3 direction[5];
    u8 unk_3C[12];
} PieceDirections;
