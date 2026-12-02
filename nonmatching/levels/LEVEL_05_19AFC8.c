/* USA LEVEL_05.REL 0x19AFC8, 364 bytes.
 * Measured with gnu-ee-trial-divpad/gnu-ee-trial (-O2 -G0).
 * 364/364 bytes, 16 differing words, first word +0x8C.
 * Recover the three-component subtraction schedule and the single pre-sqrt padding under a qualified route.
 */
typedef struct {
    char pad00[4];
    float *bounds;
} Config;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[0x18];
    Config *config;
} Obj;

extern float D_212E28[3];
extern float D_212E38[3];
extern float sqrtf(float x);
extern void func_07FBB8(float *out, void *source);
extern void func_082AC0(float *bounds, float *lower, float *upper);

static __inline__ void copy3(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

int func_19AFC8(float *lower, float *upper, Obj *obj)
{
    Config *config = obj->config;
    float point[3];
    float radius;

    if (!config->bounds) {
        copy3(lower, D_212E28);
        copy3(upper, D_212E38);
        return 1;
    }

    func_07FBB8(point, obj);
    point[0] -= obj->position[0];
    point[1] -= obj->position[1];
    point[2] -= obj->position[2];
    radius = sqrtf(point[0] * point[0] + point[1] * point[1] + point[2] * point[2]);
    func_082AC0(config->bounds, lower, upper);
    lower[0] -= radius;
    lower[1] -= radius;
    lower[2] -= radius;
    upper[0] += radius;
    upper[1] += radius;
    upper[2] += radius;
    return 1;
}
