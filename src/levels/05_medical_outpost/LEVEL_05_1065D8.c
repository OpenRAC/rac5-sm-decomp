/* RAC5 role
 * Symbol: func_1065D8
 * Name: WriteSwirlSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a swirl effect. It moves every particle around
 *   the axis of a frame: the angle grows by the spin of the particle, the
 *   distance goes from the start radius to the end radius and the height falls
 *   by a fixed step. It fades the alpha, removes the particles whose time is
 *   over from the ends of the batch, projects the visible ones and writes two
 *   sprite corners for each. It returns the number of vertices.
 * Evidence: LEVEL_05_106E40.c passes this function as the callback of a
 *   render batch. The vertex layout, the projection and the removal of
 *   finished particles are the same as in the other batch callbacks.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1065D8; one complete USA placement
 */

/* LEVEL_05.REL:0x1065D8 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Frame;

typedef struct {
    float size;
    char pad_04[0x28];
    int alpha_start;
    int alpha_end;
} Swirl;

typedef struct {
    unsigned int color;
    float height;
    float angle;
    float time;
    float radius_start;
    float radius_end;
    float fall;
    float spin;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    Batch batches;
    char pad_10[4];
    Swirl *swirl;
    float rate;
    Frame *frame;
} Group;

typedef struct {
    float m[4][4];
    char pad_40[0x80];
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
} View;

typedef struct {
    View *view;
    unsigned int texture;
} Settings;

extern float cosf(float x);
extern float sinf(float x);
extern float fmodf(float x, float y);

static __inline__ float Mix(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < 0.0f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ int MixInt(int a, int b, float t)
{
    return (int)((b - a) * t) + a;
}

static __inline__ void SetColor(Vertex *vertex, const unsigned int *color)
{
    vertex->r = (float)(*color & 0xFF) * 0.5f;
    vertex->g = (float)((*color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((*color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((*color & 0xFF000000) >> 24) * 0.5f;
}

int func_1065D8(Vertex *out, int capacity, Group *group, Settings *settings)
{
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    View *view = settings->view;
    unsigned int texture = settings->texture;
    Swirl *swirl = group->swirl;
    Frame *frame = group->frame;
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    Batch *batch;

    for (batch = group->batches.next; batch != &group->batches; batch = batch->next) {
        Particle *first;
        Particle *last;
        Particle *particle;
        int room = end - vertex;

        if (room < batch->count * 2) {
            batch->count = room / 2;
            if (batch->count == 0)
                continue;
        }
        first = batch->particles + batch->first;
        last = first + batch->count;
        particle = first;
        do {
            particle->time += group->rate;
            if (particle->time > 1.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    last--;
                    *particle = *last;
                }
            } else {
                float radius, across, along, x, y, z, size;
                float clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
                float scale, half_width, half_height, distance_x, distance_y;
                int left, top, right, bottom, level;

                particle->angle += particle->spin;
                WrapAngle(particle->angle); /* the wrapped angle is not stored */
                radius = Mix(particle->radius_start, particle->radius_end, particle->time);
                particle->height -= particle->fall;
                across = cosf(particle->angle) * radius;
                along = sinf(particle->angle) * radius;
                x = frame->position.x + frame->right.x * across + frame->up.x * along + frame->front.x * particle->height;
                y = frame->position.y + frame->right.y * across + frame->up.y * along + frame->front.y * particle->height;
                z = frame->position.z + frame->right.z * across + frame->up.z * along + frame->front.z * particle->height;
                particle->color = (particle->color & 0xFFFFFF) | (MixInt(swirl->alpha_start, swirl->alpha_end, particle->time) << 24);
                /* Skips the sprite when it is behind the camera or completely off the screen. */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 171 of 538 words differ */
                    clip_x = x * m00 + y * m10 + z * m20 + m30;
                    clip_y = x * m01 + y * m11 + z * m21 + m31;
                    clip_z = x * m02 + y * m12 + z * m22 + m32;
                    clip_w = x * m03 + y * m13 + z * m23 + m33;
                    size = swirl->size;
                    if (clip_w < size)
                        goto next;
                    inverse = 1.0f / clip_w;
                    screen_x = clip_x * inverse;
                    screen_y = clip_y * inverse;
                    screen_z = clip_z * inverse;
                    scale = size * inverse;
                    half_width = scale_x * scale;
                    half_height = scale_y * scale;
                    left = center_x + screen_x - half_width;
                    top = center_y + screen_y - half_height;
                    right = center_x + screen_x + half_width;
                    bottom = center_y + screen_y + half_height;
                    level = center_z + screen_z;
                    distance_x = __builtin_fabsf(screen_x) - half_width;
                    distance_y = __builtin_fabsf(screen_y) - half_height;
                    if (limit_x < distance_x || limit_y < distance_y)
                        goto next;
                } while (0);
                /* Writes the two corners of the sprite. */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 538 words differ */
                    vertex->u = 0.0f;
                    vertex->v = 0.0f;
                    vertex->x = left;
                    vertex->y = top;
                    vertex->z = level;
                    vertex->w = 1.0f;
                    SetColor(vertex, &particle->color);
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                        Vertex *second = vertex + 1;

                        second->u = texture & 0xFFFF;
                        second->v = (texture >> 16) & 0xFFFF;
                        second->q = 1.0f;
                        SetColor(second, &particle->color);
                        second->x = right;
                        second->y = bottom;
                        second->z = level;
                        second->w = 1.0f;
                    } while (0);
                } while (0);
                vertex += 2;
            next:
                particle++;
            }
        } while (particle != last);
        batch->count = last - first;
        batch->first = first - batch->particles;
    }
    return vertex - out;
}
