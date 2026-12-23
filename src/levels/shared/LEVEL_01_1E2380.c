/* RAC5 role
 * Symbol: func_1E2380
 * Name: BuildPointSprites
 * Kind: descriptive
 * Subsystem: Effects / Point sprites
 * Confidence: medium
 * Behavior: Ages the points of every batch in a linked list, removes the
 *   dead ones by moving the last point into their place, pulls each live point
 *   toward the eye by a fixed distance and projects it. For every point inside
 *   the view it writes two vertices, the top left and bottom right corner of a
 *   screen aligned sprite, and returns the number of vertices written. A batch
 *   is shortened when the output buffer is nearly full.
 * Evidence: The view record supplies a 4 by 4 matrix, the eye at 0x70, the
 *   screen center at 0xC0, the clip limits at 0xCC and the scale at 0xD4. The
 *   caller and the effect that fills the batches are still unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E2380, LEVEL_02.REL + 0x1F7018,
 *   LEVEL_03.REL + 0x1F9310 and 8 more placements of this source; 11 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E2380 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[4];
    float size;
    float pull;
    float elapsed;
} Timing;

typedef struct {
    float life;
    Vec3 position;
    const Timing *timing;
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
    unsigned short width;
    unsigned short height;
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

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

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

static __inline__ void SetColor(Vertex *v, float level)
{
    v->r = level;
    v->g = level;
    v->b = level;
    v->a = level;
}

int func_1E2380(Vertex *output, int capacity, Batch *head, const Context *context)
{
    Vertex *out;
    Vertex *end;
    const View *view;
    unsigned int width;
    unsigned int height;
    float eye_x;
    float eye_y;
    float eye_z;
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
    height = context->height;
    width = context->width;
    eye_x = view->eye.x;
    eye_y = view->eye.y;
    eye_z = view->eye.z;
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
            const Timing *timing;
            float life;
            float x;
            float y;
            float z;
            float dx;
            float dy;
            float dz;
            float square;
            float clip_x;
            float clip_y;
            float clip_z;
            float clip_w;
            float inverse;
            float near;
            float size;
            float screen_x;
            float screen_y;
            float screen_z;
            float over_x;
            float over_y;
            Vertex *second;
            float half_width;
            float half_height;
            int left;
            int top;
            int right;
            int bottom;
            int depth;

            timing = point->timing;
            life = point->life - timing->elapsed;
            if (life < 0.0f) {
                stop--;
                *point = *stop;
                continue;
            }
            point->life = life;
            x = point->position.x;
            y = point->position.y;
            z = point->position.z;
            dx = eye_x - x;
            dy = eye_y - y;
            dz = eye_z - z;
            square = dx * dx + dy * dy + dz * dz;
            if (square > 2.3841858e-07f) {
                float inverse;
                float pull;

                inverse = 1.0f / Sqrt(square);
                pull = timing->pull * inverse;
                x += dx * pull;
                y += dy * pull;
                z += dz * pull;
            }
            near = timing->size;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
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
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                out->s = 0.0f;
                out->t = 0.0f;
                SetPosition(out, left, top, depth);
                SetColor(out, 128.0f);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                    second = out + 1;
                    second->s = (float)width;
                    second->t = (float)height;
                    second->q = 1.0f;
                    SetColor(second, 128.0f);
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
