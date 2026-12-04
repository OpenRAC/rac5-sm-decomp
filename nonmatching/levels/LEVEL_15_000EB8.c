/* USA LEVEL_15:0x000EB8. Copies the camera orientation and fills its horizontal and vertical
 * angles. The pinned GNU EE profile at -O2 -G0 links 128 bytes for the
 * 116-byte body at both placements, with 27 differing words from +0x0.
 * Revisit how the embedded transform address is computed after the calls.
 */
typedef struct {
    float f0;
    float f4;
    float f8;
} S;

typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
} D;

typedef struct {
    D d0;
    D d1;
    D d2;
    D d3;
} Big;

typedef struct {
    S s0;
    S s1;
    S s2;
    S s3;
} Src;

typedef struct {
    Src *basis;
    Big transform;
    float horizontal_angle;
    float vertical_angle;
} CameraSetup;

extern void func_0E9818(Big *dst, Src *src);
extern float func_060E90(float vertical_angle);

Big *func_000EB8(float *horizontal, float *vertical, int view, CameraSetup *setup)
{
    float angle;

    func_0E9818(&setup->transform, setup->basis);
    *vertical = setup->vertical_angle;
    angle = setup->horizontal_angle;
    if (angle == 0.0f)
        angle = func_060E90(setup->vertical_angle);
    *horizontal = angle;
    return &setup->transform;
}
