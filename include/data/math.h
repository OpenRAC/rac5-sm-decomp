/* Vectors and matrices of the initialised data. */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct {
    f32 x;
    f32 z;
} HorizontalOffset;

typedef struct {
    Vec3 value;
    u8 unk_0C[132];
} VectorBlock;

typedef struct {
    f32 right;
    f32 forward;
} HorizontalDistances;

typedef struct {
    s32 first;
    s32 second;
} SignedPair;

typedef struct {
    Matrix matrix;
    u8 unk_40[8];
} MatrixBlock;

typedef struct {
    f32 x;
    f32 y;
} Vec2;

typedef struct {
    Vec4 vector;
    ResourceNames resources;
} VectorWithResources;

typedef struct {
    Vec3 xyz;
    u8 unk_0C[4];
} VectorSlot;
