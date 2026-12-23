/* RAC5 role
 * Symbol: func_0E73B0
 * Name: DrawCameraFlashSprites
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: high
 * Behavior: Draw callback of a flash that stays at a fixed place in front of
 *   the camera. For every live entry it takes the size from the remaining
 *   time, projects the point, skips sprites off the screen and writes two
 *   corner vertices with a color whose channels grow with the time. Returns
 *   the number of vertices written, never more than the capacity.
 * Evidence: The registration function LEVEL_16:0x0E7A98 passes this function
 *   as the draw callback with the update function LEVEL_16:0x0E72E8, whose
 *   entries hold the remaining time and a settings pointer. The matrix, clip
 *   limits and scales come from the camera record of the draw context. Which
 *   weapon or effect uses it is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0E73B0, LEVEL_17.REL + 0x0E62D8,
 *   LEVEL_18.REL + 0x0E5170 and 2 more placements of this source; 5 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x0E73B0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[4][4];
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    unsigned char pad80[0x40];
    float offsetX, offsetY, offsetZ;
    float clipX, clipY;
    float scaleX, scaleY;
} Camera;

typedef struct {
    Camera *camera;
    unsigned int size;
} DrawContext;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    unsigned char pad00[0x20];
    float size;
    float sizeRate;
    float red;
    float redRate;
    float green;
    float greenRate;
    float blue;
    float blueRate;
    float alpha;
    float fadeRate;
} Flash;

typedef struct {
    float remaining;
    const Flash *flash;
    unsigned int pad08;
    unsigned int pad0C;
} Entry;

typedef struct Page {
    struct Page *prev;
    struct Page *next;
    Entry *entries;
    unsigned short start;
    unsigned short count;
} Page;

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(a - b)) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + __builtin_fabsf(a - b)) * 0.5f;
}

static __inline__ float Row(float x, float y, float z, float w, float a, float b, float c, float d)
{
    return x * a + y * b + z * c + w * d;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ unsigned int Pack(float r, float g, float b, float a)
{
    return ((int)a << 24) | ((int)b << 16) | ((int)g << 8) | (int)r;
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

int func_0E73B0(Vertex *out, int capacity, Page *head, DrawContext *context)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    Camera *camera = context->camera;
    unsigned int texture = context->size;
    Vec4 point;
    float offsetX;
    float offsetY;
    float clipX;
    float clipY;
    float scaleX;
    float scaleY;
    float m00, m01, m03;
    float m10, m11, m13;
    float m20, m21, m23;
    float m30, m31, m33;
    Page *page;

    AddScaled(&point, &camera->position, &camera->forward, 0.2f);
    AddScaled(&point, &point, &camera->right, -0.6f);
    offsetX = camera->offsetX;
    offsetY = camera->offsetY;
    clipX = camera->clipX;
    clipY = camera->clipY;
    scaleX = camera->scaleX;
    scaleY = camera->scaleY;
    m00 = camera->m[0][0];
    m01 = camera->m[0][1];
    m03 = camera->m[0][3];
    m10 = camera->m[1][0];
    m11 = camera->m[1][1];
    m13 = camera->m[1][3];
    m20 = camera->m[2][0];
    m21 = camera->m[2][1];
    m23 = camera->m[2][3];
    m30 = camera->m[3][0];
    m31 = camera->m[3][1];
    m33 = camera->m[3][3];
    for (page = head->next; page != head; page = page->next) {
        Entry *entry;
        Entry *end;

        if (limit - vertex < page->count * 2) {
            page->count = (limit - vertex) / 2;
            if (page->count == 0)
                continue;
        }
        entry = page->entries + page->start;
        end = entry + page->count;
        do {
            const Flash *flash = entry->flash;
            float time = Max(0.0f, entry->remaining);
            float size = flash->size + flash->sizeRate * time;
            float fade;
            int left, top, right, bottom;
            unsigned int color;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 189 of 442 words differ */
                float x = Row(point.x, point.y, point.z, 1.0f, m00, m10, m20, m30);
                float y = Row(point.x, point.y, point.z, 1.0f, m01, m11, m21, m31);
                float w = Row(point.x, point.y, point.z, 1.0f, m03, m13, m23, m33);
                float inverse, screen_x, screen_y, scale, half_width, half_height, over_x, over_y;

                if (w < size)
                    goto next;
                inverse = 1.0f / w;
                screen_x = x * inverse;
                screen_y = y * inverse;
                scale = size * inverse;
                half_width = scaleX * scale;
                half_height = scaleY * scale;
                over_x = __builtin_fabsf(screen_x) - half_width;
                over_y = __builtin_fabsf(screen_y) - half_height;
                left = offsetX + screen_x - half_width;
                top = offsetY + screen_y - half_height;
                right = offsetX + screen_x + half_width;
                bottom = offsetY + screen_y + half_height;
                if (over_x > clipX || over_y > clipY)
                    goto next;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 19 of 442 words differ */
                fade = Min(1.0f, flash->fadeRate * time);
                color = Pack(flash->red + flash->redRate * fade, flash->green + flash->greenRate * fade, flash->blue + flash->blueRate * fade, flash->alpha * fade);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 412 of 442 words differ */
                    vertex->u = 0.0f;
                    vertex->v = 0.0f;
                    vertex->x = left;
                    vertex->y = top;
                    vertex->z = 65535.0f;
                    vertex->w = 1.0f;
                    SetColor(vertex, color);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                    Vertex *second = vertex + 1;

                    second->u = texture & 0xFFFF;
                    second->v = (texture >> 16) & 0xFFFF;
                    second->q = 1.0f;
                    SetColor(second, color);
                    second->x = right;
                    second->y = bottom;
                    second->z = 65535.0f;
                    second->w = 1.0f;
                } while (0);
            } while (0);
            vertex += 2;
        next:
            entry++;
        } while (entry != end);
    }
    return vertex - out;
}
