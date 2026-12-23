/* RAC5 role
 * Symbol: DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes
 * Name: DISPLAY_BuildFrustumPlanes
 * Kind: recovered
 * Subsystem: Graphics / Projection
 * Confidence: high
 * Behavior: Multiplies an optional model matrix, a view matrix and a
 *   projection matrix and derives sixteen clip planes from the product: six
 *   render planes, six visibility planes and four guard planes. The view, the
 *   projection and the output fall back to g_viewMat, g_projMat and
 *   g_WorldClipPlanes when the pointer is null. Each plane is divided by the
 *   length of its normal when that length is above 0.0001.
 * Evidence: The boot symbol table names this address, and
 *   CAMERA_CommitToDisplay calls it with four null pointers. g_clipMat
 *   receives the matrix product, and each plane is the fourth column of that
 *   product, scaled for the render and guard sets, plus or minus one of the
 *   first three columns.
 * Scope: SCUS_976.15, BOOT 0x01E88B08, one placement
 */

/* USA boot 0x01E88B08, 2492 bytes. */
typedef struct {
    float x, y, z, w;
} Plane;

typedef struct {
    Plane r[4];
} Matrix4;

typedef struct {
    Plane render[6];
    Plane visibility[6];
    Plane guard[4];
} ClipPlanes;

extern Matrix4 g_viewMat;
extern Matrix4 g_projMat;
extern Matrix4 g_clipMat;
extern ClipPlanes g_WorldClipPlanes;

extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(Matrix4 *dst, const Matrix4 *a, const Matrix4 *b);
extern float sqrtf(float);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* plane = scale * (fourth column) +/- (one of the first three columns) of the combined matrix */
#define SET_PLANE(plane, scale, op, column) \
    plane.x = scale g_clipMat.r[0].w op g_clipMat.r[0].column; \
    plane.y = scale g_clipMat.r[1].w op g_clipMat.r[1].column; \
    plane.z = scale g_clipMat.r[2].w op g_clipMat.r[2].column; \
    plane.w = scale g_clipMat.r[3].w op g_clipMat.r[3].column;

#define NORMALISE_PLANE(plane) \
    { \
        float len = Sqrt(plane.x * plane.x + plane.y * plane.y + plane.z * plane.z); \
        if (len > 0.0001f) { \
            float inv = 1.0f / len; \
            plane.x *= inv; \
            plane.y *= inv; \
            plane.z *= inv; \
            plane.w *= inv; \
        } \
    }

void DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes(Matrix4 *model, Matrix4 *view, Matrix4 *projection, ClipPlanes *out)
{
    Matrix4 v;
    Matrix4 p;
    Matrix4 m;
    Matrix4 mv;
    float renderX = 7.8125f;
    float renderY = 8.928572f;
    float guardX = 4.0f;
    float guardY = 4.571429f;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    if (out == 0)
        out = &g_WorldClipPlanes;
    if (view == 0)
        view = &g_viewMat;
    if (projection == 0)
        projection = &g_projMat;
    v = *view;
    p = *projection;
    if (model != 0) {
        m = *model;
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&mv, &m, &v);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&g_clipMat, &mv, &p);
    } else {
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&g_clipMat, &v, &p);
    }
    SET_PLANE(out->visibility[0], , +, x)
    SET_PLANE(out->render[0], renderX *, +, x)
    SET_PLANE(out->guard[0], guardX *, +, x)
    SET_PLANE(out->visibility[1], , -, x)
    SET_PLANE(out->render[1], renderX *, -, x)
    SET_PLANE(out->guard[1], guardX *, -, x)
    SET_PLANE(out->visibility[2], , +, y)
    SET_PLANE(out->render[2], renderY *, +, y)
    SET_PLANE(out->guard[2], guardY *, +, y)
    SET_PLANE(out->visibility[3], , -, y)
    SET_PLANE(out->render[3], renderY *, -, y)
    SET_PLANE(out->guard[3], guardY *, -, y)
    SET_PLANE(out->visibility[4], , +, z)
    SET_PLANE(out->render[4], 2.0f *, +, z)
    SET_PLANE(out->visibility[5], , -, z)
    SET_PLANE(out->render[5], , -, z)
    for (i = 0; i < 6; i++) {
        NORMALISE_PLANE(out->visibility[i])
    }
    for (j = 0; j < 6; j++) {
        NORMALISE_PLANE(out->render[j])
    }
    for (k = 0; k < 4; k++) {
        NORMALISE_PLANE(out->guard[k])
    }
}
