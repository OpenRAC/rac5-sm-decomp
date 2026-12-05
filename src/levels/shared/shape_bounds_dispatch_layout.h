typedef union {
    struct { float x, y, z; } coordinates;
    float values[3];
} Vec3;

struct Shape {
    int kind;
    Vec3 center;
    float word10;
    float dimensions[3];
};

extern void func_080FE0(float *, float *, float *, float *);
extern float sqrtf(float);

static __inline__ float LengthXZSquared(Vec3 *center)
{
    return center->coordinates.x * center->coordinates.x + center->coordinates.z * center->coordinates.z;
}
