/* Project the Rykan V pulsing sprite and fill its two render vertices.
 *
 * The qualified divide-padding route emits 1788 bytes for the 1860-byte
 * USA body. The first difference is +0x00. Reopen by reviewing the projection
 * and packet blocks independently, including their register and import lifetimes.
 */
typedef struct {
    float x, y, z;
} Point;

typedef struct {
    float projection[4][4];
    unsigned char reserved_40[0x30];
    Point eye;
    unsigned char reserved_7c[0x44];
    Point viewport_bias;
    float clip_x;
    float clip_y;
    float extent_x;
    float extent_y;
} RenderView;

typedef struct {
    Point origin;
    float phase;
    unsigned char reserved_10[4];
    float width;
    float pulse;
    unsigned int format;
    unsigned int color;
} Sprite;

typedef struct {
    float texture[3];
    unsigned char reserved_0c[4];
    float color[4];
    float position[4];
} Vertex;

extern const int D_002258F8[];
extern const int D_00225920[];
extern int D_002B3B08[1];
extern int D_002B3B10[1];
extern int D_002B3B28;
extern int D_002B3B30;
extern int D_002B3B38;

extern float sqrtf(float value);
extern float sinf(float value);
extern int func_09F040(Vertex *vertices, int count, unsigned int format,
                        int option0, int option1, int option2, int option3);
extern void func_09FA20(unsigned int *width, unsigned int *height,
                        unsigned int texture);

static __inline__ Vertex *allocate_sprite(unsigned int format)
{
    unsigned int index = (format & 0x3c) >> 2;
    int alignment = D_00225920[index];
    int current = D_002B3B08[0];
    int start = (current + alignment - 1) & -alignment;
    int remaining = D_002B3B10[0] - (start - current);
    int size = 2 * D_002258F8[index];
    Vertex *vertices = (Vertex *)start;

    if (remaining < size)
        return 0;
    D_002B3B10[0] = remaining - size;
    D_002B3B08[0] = start + size;
    D_002B3B28 = 0;
    D_002B3B30 = 0;
    D_002B3B38 = -1;
    if (!func_09F040(vertices, 2, format, 0, 0, 0, 0))
        return 0;
    return vertices;
}

static __inline__ void set_color(Vertex *vertex, unsigned int color)
{
    vertex->color[0] = 0.5f * (float)(color & 0xff);
    vertex->color[1] = 0.5f * (float)((color >> 8) & 0xff);
    vertex->color[2] = 0.5f * (float)((color >> 16) & 0xff);
    vertex->color[3] = 0.5f * (float)(color >> 24);
}

void func_0EF038(const RenderView *view, const Sprite *sprite)
{
    Point delta;
    Point point;
    float distance2;
    float extent;
    float px, py, pz, pw;
    float inverse_w;
    float radius_x, radius_y;
    float screen_x, screen_y, screen_z;
    int x0, y0, x1, y1, z;
    Vertex *vertices;
    unsigned int width, height, texture, color;

    delta.x = view->eye.x - sprite->origin.x;
    delta.y = view->eye.y - sprite->origin.y;
    delta.z = view->eye.z - sprite->origin.z;
    distance2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (!(distance2 < 2.3841858e-7f)) {
        float scale = (0.5f * sprite->width) / sqrtf(distance2);
        delta.x *= scale;
        delta.y *= scale;
        delta.z *= scale;
    }
    point.x = sprite->origin.x + delta.x;
    point.y = sprite->origin.y + delta.y;
    point.z = sprite->origin.z + delta.z;
    extent = sprite->width + sprite->pulse * sinf(sprite->phase);

    px = ((point.x * view->projection[0][0] + point.y * view->projection[1][0])
          + point.z * view->projection[2][0]) + view->projection[3][0];
    py = ((point.x * view->projection[0][1] + point.y * view->projection[1][1])
          + point.z * view->projection[2][1]) + view->projection[3][1];
    pz = ((point.x * view->projection[0][2] + point.y * view->projection[1][2])
          + point.z * view->projection[2][2]) + view->projection[3][2];
    pw = ((point.x * view->projection[0][3] + point.y * view->projection[1][3])
          + point.z * view->projection[2][3]) + view->projection[3][3];
    if (pw < extent)
        return;

    inverse_w = 1.0f / pw;
    px *= inverse_w;
    py *= inverse_w;
    radius_x = view->extent_x * (extent * inverse_w);
    radius_y = view->extent_y * (extent * inverse_w);
    screen_x = view->viewport_bias.x + px;
    screen_y = view->viewport_bias.y + py;
    screen_z = view->viewport_bias.z + pz * inverse_w;

    x0 = (int)(screen_x - radius_x);
    y0 = (int)(screen_y - radius_y);
    x1 = (int)(screen_x + radius_x);
    y1 = (int)(screen_y + radius_y);
    z = (int)screen_z;
    if (view->clip_x < __builtin_fabsf(px) - radius_x ||
        view->clip_y < __builtin_fabsf(py) - radius_y)
        return;

    vertices = allocate_sprite(sprite->format);
    if (vertices == 0)
        return;
    color = sprite->color;
    func_09FA20(&width, &height, (sprite->format >> 16) & 0x7ff);
    texture = width | (height << 16);

    vertices[0].texture[0] = 0.0f;
    vertices[0].texture[1] = 0.0f;
    vertices[0].position[3] = 1.0f;
    vertices[0].position[2] = (float)z;
    vertices[0].position[0] = (float)x0;
    vertices[0].position[1] = (float)y0;
    set_color(&vertices[0], color);

    vertices[1].texture[0] = (float)(texture & 0xffff);
    vertices[1].texture[1] = (float)(texture >> 16);
    vertices[1].texture[2] = 1.0f;
    set_color(&vertices[1], color);
    vertices[1].position[2] = (float)z;
    vertices[1].position[3] = 1.0f;
    vertices[1].position[0] = (float)x1;
    vertices[1].position[1] = (float)y1;
}
