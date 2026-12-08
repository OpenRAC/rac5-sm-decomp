/* Transform the input point and advance the angle record. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    float f[2];
    int w;
} Record;

typedef struct {
    Record rec;
    float angle;
    float delta;
} Body;

extern void func_12C1D8(Vec3 *dst, Mat4 *matrix, Vec3 *position);
extern void func_0EEF68(Body *body, Record *src);

void func_0EEFF8(Body *body, Vec3 *position, Mat4 *matrix)
{
    union {
        Vec3 vector;
        Record record;
    } transformed;

    func_12C1D8(&transformed.vector, matrix, position);
    func_0EEF68(body, &transformed.record);
}
