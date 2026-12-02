/* USA FRONTEND.REL:0x003EB0. Builds three sets of frustum planes.
 *
 * GNU EE trial with division padding links 2340 of 2492 bytes. The first difference at +0x00 is the frame.
 * Revisit the plane-component and coefficient live ranges across the matrix calls and the three sqrtf fallbacks.
 */
typedef struct {
    float x, y, z, w;
} Plane;

typedef struct {
    float rows[4][4];
} Matrix4;

typedef struct {
    Plane render[6];
    Plane visibility[6];
    Plane guard[4];
} ClipPlanes;

extern Matrix4 D_0010BE80;
extern Matrix4 D_0010BEC0;
extern Matrix4 D_0010BF00;
extern ClipPlanes D_0010BF40;

extern void func_01EA30(Matrix4 *out, const Matrix4 *left, const Matrix4 *right);
extern float sqrtf(float value);

#define SET_PLANE(plane, operation, column, sign) \
    do { \
        (plane).x = operation(0) sign matrix->rows[0][column]; \
        (plane).y = operation(1) sign matrix->rows[1][column]; \
        (plane).z = operation(2) sign matrix->rows[2][column]; \
        (plane).w = operation(3) sign matrix->rows[3][column]; \
    } while (0)

#define W(row) matrix->rows[row][3]
#define RENDER_X(row) (7.8125f * W(row))
#define GUARD_X(row) (4.0f * W(row))
#define RENDER_Y(row) (8.9285717f * W(row))
#define GUARD_Y(row) (4.5714288f * W(row))
#define RENDER_NEAR(row) (2.0f * W(row))

static __inline__ void normalize_planes(Plane *plane, unsigned int count)
{
    unsigned int i;
    for (i = 0; i < count; i++, plane++) {
        float length = sqrtf(plane->x * plane->x + plane->y * plane->y + plane->z * plane->z);
        if (length > 0.0001f) {
            float inverse_length = 1.0f / length;
            plane->x *= inverse_length;
            plane->y *= inverse_length;
            plane->z *= inverse_length;
            plane->w *= inverse_length;
        }
    }
}

void func_003EB0(Matrix4 *transform, Matrix4 *view, Matrix4 *projection, ClipPlanes *planes)
{
    Matrix4 view_copy, projection_copy;
    Matrix4 transform_copy, combined;
    Matrix4 *matrix = &D_0010BF00;

    if (!planes)
        planes = &D_0010BF40;
    if (!view)
        view = &D_0010BE80;
    if (!projection)
        projection = &D_0010BEC0;

    view_copy = *view;
    projection_copy = *projection;
    if (transform) {
        transform_copy = *transform;
        func_01EA30(&combined, &transform_copy, &view_copy);
        func_01EA30(matrix, &combined, &projection_copy);
    } else {
        func_01EA30(matrix, &view_copy, &projection_copy);
    }

    SET_PLANE(planes->visibility[0], W, 0, +);
    SET_PLANE(planes->render[0], RENDER_X, 0, +);
    SET_PLANE(planes->guard[0], GUARD_X, 0, +);
    SET_PLANE(planes->visibility[1], W, 0, -);
    SET_PLANE(planes->render[1], RENDER_X, 0, -);
    SET_PLANE(planes->guard[1], GUARD_X, 0, -);

    SET_PLANE(planes->visibility[2], W, 1, +);
    SET_PLANE(planes->render[2], RENDER_Y, 1, +);
    SET_PLANE(planes->guard[2], GUARD_Y, 1, +);
    SET_PLANE(planes->visibility[3], W, 1, -);
    SET_PLANE(planes->render[3], RENDER_Y, 1, -);
    SET_PLANE(planes->guard[3], GUARD_Y, 1, -);

    SET_PLANE(planes->visibility[4], W, 2, +);
    SET_PLANE(planes->render[4], RENDER_NEAR, 2, +);
    SET_PLANE(planes->visibility[5], W, 2, -);
    SET_PLANE(planes->render[5], W, 2, -);

    normalize_planes(planes->visibility, 6);
    normalize_planes(planes->render, 6);
    normalize_planes(planes->guard, 4);
}
