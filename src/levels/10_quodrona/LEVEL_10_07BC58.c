/* RAC5 role
 * Symbol: func_07BC58
 * Name: UpdateClipPlanes
 * Kind: descriptive
 * Subsystem: Camera / Culling
 * Confidence: high
 * Behavior: Multiplies an optional model matrix, a view matrix and a
 *   projection matrix and derives sixteen clip planes from the product: six
 *   render planes, six visibility planes and four guard planes. The view, the
 *   projection and the output fall back to global storage when the pointer is
 *   null. Each plane is divided by the length of its normal when that length
 *   is above 0.0001.
 * Evidence: func_123238 multiplies two matrices and D_00243AF0 receives the
 *   product. Each plane is the fourth column of the product, scaled for the
 *   render and guard sets, plus or minus one of the first three columns, which
 *   is the usual frustum plane extraction. D_00243A70, D_00243AB0 and
 *   D_00243B30 are the default view, projection and output.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x07BC58; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x07BC58 */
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

extern Matrix4 D_00243A70;
extern Matrix4 D_00243AB0;
extern Matrix4 D_00243AF0;
extern ClipPlanes D_00243B30;

extern void func_123238(Matrix4 *dst, Matrix4 *a, Matrix4 *b);
extern float sqrtf(float);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* plane = scale * (fourth column) +/- (one of the first three columns) of the combined matrix */
#define SET_PLANE(plane, scale, op, column) \
    plane.x = scale D_00243AF0.r[0].w op D_00243AF0.r[0].column; \
    plane.y = scale D_00243AF0.r[1].w op D_00243AF0.r[1].column; \
    plane.z = scale D_00243AF0.r[2].w op D_00243AF0.r[2].column; \
    plane.w = scale D_00243AF0.r[3].w op D_00243AF0.r[3].column;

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

void func_07BC58(Matrix4 *model, Matrix4 *view, Matrix4 *projection, ClipPlanes *out)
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
        out = &D_00243B30;
    if (view == 0)
        view = &D_00243A70;
    if (projection == 0)
        projection = &D_00243AB0;
    v = *view;
    p = *projection;
    if (model != 0) {
        m = *model;
        func_123238(&mv, &m, &v);
        func_123238(&D_00243AF0, &mv, &p);
    } else {
        func_123238(&D_00243AF0, &v, &p);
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
