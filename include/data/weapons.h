/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    f32 range[8];
} MootatorRangeRow;

typedef struct {
    u8 unk_00[36];
} WeaponAimRecord;

typedef struct {
    Vec3 position[7];
} RynoShotPattern;

typedef struct {
    u8 direction_index[4];
} RocketDirectionRow;

typedef struct {
    f32 speed;
    f32 spread;
    f32 gravity;
    f32 lift;
} MeleeArc;

typedef struct {
    Vec3 start;
    Vec3 end;
} WeaponTrailSegment;

typedef struct {
    WeaponTrailSegment segment;
    u8 unk_18[24];
    void *basis;
} WeaponTrailStyle;

typedef struct {
    Vec4 point;
    u8 unk_10[16];
} ShieldChargerData;

typedef struct {
    WeaponTrailSegment segment;
    u8 unk_18[20];
} WeaponSparkData;
