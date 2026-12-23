/* RAC5 role
 * Symbol: func_1243A0
 * Name: DrawTracerDots
 * Kind: descriptive
 * Subsystem: Effects / Shots
 * Confidence: medium
 * Behavior: Draw callback of a list of shots. For each shot it projects a
 *   row of growing dots ahead of its position and writes two sprite corners
 *   for every dot in front of the camera and inside the screen limits. It
 *   stops a group when the room runs out and returns the number of vertices
 *   written.
 * Evidence: LEVEL_15:0x124840 registers this address together with the
 *   update at LEVEL_15:0x124070 for the same 0x20 byte shot records. The view
 *   supplies the matrix, the screen centre and the limits, and the dot size
 *   grows with time up to its full value. Which weapon fires the shots is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1243A0, LEVEL_21.REL + 0x1243A0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1243A0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float s;
    float t;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    char pad_00[4];
    float size;
    char pad_08[0xC];
    int dots;
    char pad_18[0xC];
    float grow_rate;
    float size_step;
    float spacing;
} ShotStyle;

typedef struct {
    float time;
    Vec3 position;
    Vec3 velocity;
    const ShotStyle *style;
} Shot;

typedef struct Group {
    char pad_00[4];
    struct Group *next;
    Shot *items;
    unsigned short first;
    unsigned short count;
} Group;

typedef struct {
    float m[4][4];
    char pad_40[0x80];
    float center_x;
    float center_y;
    float depth_offset;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    const View *view;
    unsigned short width;
    unsigned short height;
} DrawInfo;

extern float fabsf(float value);

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void SetColor(Vertex *v, float r, float g, float b, float a)
{
    v->r = r;
    v->g = g;
    v->b = b;
    v->a = a;
}

static __inline__ void SetFirstCorner(Vertex *v, float s, float t, int x, int y, int z)
{
    v->s = s;
    v->t = t;
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
    SetColor(v, 128.0f, 128.0f, 128.0f, 128.0f);
}

static __inline__ void SetLastCorner(Vertex *v, unsigned int s, unsigned int t, int x, int y, float z)
{
    v->s = s;
    v->t = t;
    v->q = 1.0f;
    SetColor(v, 128.0f, 128.0f, 128.0f, 128.0f);
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

#define ADD_FIRST_CORNER(vertex, x, y, z) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 13 of 296 words differ */ \
        SetFirstCorner(vertex, 0.0f, 0.0f, x, y, z); \
    } while (0)

#define ADD_LAST_CORNER(vertex, s, t, x, y) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 17 of 296 words differ */ \
        Vertex *corner = (vertex) + 1; \
        SetLastCorner(corner, s, t, x, y, corner[-1].z); \
    } while (0)

int func_1243A0(Vertex *vertices, int room, Group *list, const DrawInfo *info)
{
    const View *view = info->view;
    float center_x = view->center_x;
    float center_y = view->center_y;
    float depth_offset = view->depth_offset;
    float limit_x = view->limit_x;
    float limit_y = view->limit_y;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float m00 = view->m[0][0];
    float m01 = view->m[0][1];
    float m02 = view->m[0][2];
    float m03 = view->m[0][3];
    float m10 = view->m[1][0];
    float m11 = view->m[1][1];
    float m12 = view->m[1][2];
    float m13 = view->m[1][3];
    float m20 = view->m[2][0];
    float m21 = view->m[2][1];
    float m22 = view->m[2][2];
    float m23 = view->m[2][3];
    float m30 = view->m[3][0];
    float m31 = view->m[3][1];
    float m32 = view->m[3][2];
    float m33 = view->m[3][3];
    unsigned int height = info->height;
    unsigned int width = info->width;
    Vertex *vertex = vertices;
    Group *group;

    room >>= 1;
    for (group = list->next; group != list; group = group->next) {
        Shot *shot = group->items + group->first;
        Shot *end = shot + group->count;

        do {
            const ShotStyle *style = shot->style;
            float time = shot->time;
            float grown = Min(style->grow_rate * time, 1.0f);
            float size = style->size * grown;
            float size_step = style->size_step * grown;
            float spacing = style->spacing;
            int dots = style->dots;
            float start_x = shot->position.x;
            float start_y = shot->position.y;
            float start_z = shot->position.z;
            float velocity_x = shot->velocity.x;
            float velocity_y = shot->velocity.y;
            float velocity_z = shot->velocity.z;
            float x, y, z;
            float step_x, step_y, step_z;
            Shot *next;

            if (room < dots) {
                end = shot;
                break;
            }
            x = start_x + velocity_x * time;
            y = start_y + velocity_y * time;
            z = start_z + velocity_z * time;
            step_x = velocity_x * spacing;
            step_y = velocity_y * spacing;
            step_z = velocity_z * spacing;
            next = shot + 1;
            room -= dots;
            for (;;) {
                int left, top, right, bottom, depth;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                    float clip_x = x * m00 + y * m10 + z * m20 + m30;
                    float clip_y = x * m01 + y * m11 + z * m21 + m31;
                    float clip_z = x * m02 + y * m12 + z * m22 + m32;
                    float clip_w = x * m03 + y * m13 + z * m23 + m33;
                    float inverse;
                    float half, half_width, half_height;
                    float screen_x, screen_y, screen_z;
                    float over_x, over_y;

                    if (clip_w < size)
                        goto next_dot;
                    inverse = 1.0f / clip_w;
                    screen_z = clip_z * inverse;
                    half = size * inverse;
                    half_width = scale_x * half;
                    half_height = scale_y * half;
                    screen_x = clip_x * inverse;
                    screen_y = clip_y * inverse;
                    left = (int)(center_x + screen_x - half_width);
                    top = (int)(center_y + screen_y - half_height);
                    right = (int)(center_x + screen_x + half_width);
                    bottom = (int)(center_y + screen_y + half_height);
                    depth = (int)(depth_offset + screen_z);
                    over_x = fabsf(screen_x) - half_width;
                    over_y = fabsf(screen_y) - half_height;
                    if (over_x > limit_x || over_y > limit_y)
                        goto next_dot;
                } while (0);
                ADD_FIRST_CORNER(vertex, left, top, depth);
                ADD_LAST_CORNER(vertex, width, height, right, bottom);
                vertex += 2;
            next_dot:
                if (--dots == 0)
                    break;
                size += size_step;
                x += step_x;
                y += step_y;
                z += step_z;
            }
            shot = next;
        } while (shot != end);
        group->count = end - (group->items + group->first);
    }
    return vertex - vertices;
}
