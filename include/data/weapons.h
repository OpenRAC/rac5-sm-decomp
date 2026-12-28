/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    Vec3 position[7];
} RynoShotPattern;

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
