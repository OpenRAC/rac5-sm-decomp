/* RAC5 role
 * Symbol: func_000EB8
 * Name: GetFollowCameraView
 * Kind: descriptive
 * Subsystem: Camera / Follow camera
 * Confidence: high
 * Behavior: Camera callback. It builds the four by four view matrix from the
 *   transform the camera record points to, writes the vertical field of view,
 *   writes the horizontal one (computed from the vertical one when the stored
 *   value is zero) and returns the matrix inside the record. The third
 *   parameter is not read.
 * Evidence: func_0E9818 expands a 4x3 transform to a 4x4 matrix and
 *   func_060E90 is the helper of CAMERA_SetFov. LEVEL_15:0x1324A0 registers
 *   the function in the camera callback table. Which of the two angles is
 *   horizontal is taken from that helper.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x000EB8, LEVEL_21.REL + 0x000EB8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x000EB8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Transform;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Transform *target;
    Matrix matrix;
    float horizontalFov;
    float verticalFov;
} FollowCamera;

extern void func_0E9818(Matrix *matrix, const Transform *transform);
extern float func_060E90(float verticalFov);

static inline float GetHorizontalFov(const FollowCamera *camera)
{
    if (camera->horizontalFov == 0.0f)
        return func_060E90(camera->verticalFov);
    return camera->horizontalFov;
}

static inline void UpdateMatrix(FollowCamera *camera)
{
    func_0E9818(&camera->matrix, camera->target);
}

Matrix *func_000EB8(float *horizontal, float *vertical, int view, FollowCamera *camera)
{
    UpdateMatrix(camera);
    *vertical = camera->verticalFov;
    *horizontal = GetHorizontalFov(camera);
    return &camera->matrix;
}
