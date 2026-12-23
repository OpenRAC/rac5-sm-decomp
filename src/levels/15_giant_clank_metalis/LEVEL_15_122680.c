/* RAC5 role
 * Symbol: func_122680
 * Name: BuildFadingPointSprites
 * Kind: descriptive
 * Subsystem: Effects / Point sprites
 * Confidence: medium
 * Behavior: Walks a linked list of point batches and projects every point
 *   with a 4 by 4 matrix. The size and the brightness of a sprite follow the
 *   point's remaining life times its fade rate, limited to one. For every
 *   point in front of the eye and inside the clip limits it writes two
 *   vertices, the top left and the bottom right corner, with a grey color and
 *   the texture extent, and returns the number of vertices written. A batch is
 *   shortened when the output buffer is nearly full.
 * Evidence: The view record supplies the matrix, the screen center at 0xC0,
 *   the clip limits at 0xCC and the scale at 0xD4, and the same layout is used
 *   by LEVEL_01:0x1E2380. The packed extent holds two 16-bit texture sizes.
 *   The caller and the effect that fills the batches are still unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x122680, LEVEL_21.REL + 0x122680; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x122680 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[4];
    float size;
} Style;

typedef struct {
    float life;
    char pad_04[4];
    Vec3 position;
    char pad_14[0xC];
    float fade;
    const Style *style;
} Point;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Point *points;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float m[4][4];
    char pad_40[0x30];
    Vec3 eye;
    char pad_7C[0x44];
    Vec3 center;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    const View *view;
    unsigned int extent;
} Context;

typedef struct {
    float s;
    float t;
    float q;
    float pad;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ void SetPosition(Vertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->r = (float)(color & 0xFF) * 0.5f;
    v->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

int func_122680(Vertex *output, int capacity, Batch *head, const Context *context)
{
    Vertex *out;
    Vertex *end;
    const View *view;
    unsigned int extent;
    float center_x;
    float center_y;
    float center_z;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    Batch *batch;

    out = output;
    end = output + capacity;
    view = context->view;
    extent = context->extent;
    center_x = view->center.x;
    center_y = view->center.y;
    center_z = view->center.z;
    limit_x = view->limit_x;
    limit_y = view->limit_y;
    scale_x = view->scale_x;
    scale_y = view->scale_y;
    m00 = view->m[0][0];
    m01 = view->m[0][1];
    m02 = view->m[0][2];
    m03 = view->m[0][3];
    m10 = view->m[1][0];
    m11 = view->m[1][1];
    m12 = view->m[1][2];
    m13 = view->m[1][3];
    m20 = view->m[2][0];
    m21 = view->m[2][1];
    m22 = view->m[2][2];
    m23 = view->m[2][3];
    m30 = view->m[3][0];
    m31 = view->m[3][1];
    m32 = view->m[3][2];
    m33 = view->m[3][3];
    for (batch = head->next; batch != head; batch = batch->next) {
        Point *point;
        Point *stop;

        if (end - out < batch->count * 2) {
            batch->count = (end - out) / 2;
            if (batch->count == 0)
                continue;
        }
        point = batch->points + batch->first;
        stop = point + batch->count;
        do {
            float age;
            float level;
            float near;
            float x;
            float y;
            float z;
            float clip_x;
            float clip_y;
            float clip_z;
            float clip_w;
            float inverse;
            float size;
            float screen_x;
            float screen_y;
            float screen_z;
            float over_x;
            float over_y;
            float half_width;
            float half_height;
            Vertex *second;
            int left;
            int top;
            int right;
            int bottom;
            int depth;
            int shade;
            unsigned int color;

            age = point->fade * point->life;
            level = (age + 1.0f - Abs(1.0f - age)) * 0.5f;
            near = level * point->style->size;
            x = point->position.x;
            y = point->position.y;
            z = point->position.z;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                clip_x = x * m00 + y * m10 + z * m20 + m30;
                clip_y = x * m01 + y * m11 + z * m21 + m31;
                clip_z = x * m02 + y * m12 + z * m22 + m32;
                clip_w = x * m03 + y * m13 + z * m23 + m33;
                if (clip_w < near)
                    goto next;
                inverse = 1.0f / clip_w;
                size = near * inverse;
                half_width = scale_x * size;
                half_height = scale_y * size;
                screen_z = clip_z * inverse;
                screen_x = clip_x * inverse;
                screen_y = clip_y * inverse;
                left = (int)(center_x + screen_x - half_width);
                top = (int)(center_y + screen_y - half_height);
                right = (int)(center_x + screen_x + half_width);
                bottom = (int)(center_y + screen_y + half_height);
                depth = (int)(center_z + screen_z);
                over_x = Abs(screen_x) - half_width;
                over_y = Abs(screen_y) - half_height;
                if (over_x > limit_x || over_y > limit_y)
                    goto next;
            } while (0);
            shade = (int)(level * 255.9f);
            color = 0xFF000000 | (shade << 16) | (shade << 8) | shade;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes shorter */
                out->s = 0.0f;
                out->t = 0.0f;
                SetPosition(out, left, top, depth);
                SetColor(out, color);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                    second = out + 1;
                    second->s = (float)(extent & 0xFFFF);
                    second->t = (float)((extent >> 16) & 0xFFFF);
                    second->q = 1.0f;
                    SetColor(second, color);
                    SetPosition(second, right, bottom, depth);
                } while (0);
                out += 2;
            } while (0);
        next:
            point++;
        } while (point != stop);
        batch->count = stop - (batch->points + batch->first);
    }
    return out - output;
}
