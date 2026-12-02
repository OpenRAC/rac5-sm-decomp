/*
 * USA LEVEL_01:0x09C9B0. Fills a cylindrical strip with two independent radii.
 * Pinned GCC with -mno-check-zero-division and GNU assembler emit 568 of
 * 608 bytes. All 16 links differ in 114 words, first at +0x10. Retry
 * with evidence for the lifetime of each radius and the two vertex cursors,
 * then verify the cosf and sqrtf relocation sites.
 */
typedef struct {
    float s;
    float t;
    float q;
    unsigned int unused_0c;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} StripVertex;

extern float cosf(float angle);
extern float sqrtf(float value);

void func_09C9B0(StripVertex *vertices, int count, int steps,
                 float lower_radius, float upper_radius)
{
    float angle = (1.0f / (float)steps) * 6.2831855f;
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);
    int stride;
    int texture = 0;
    float lower_x = lower_radius;
    float lower_y = 0.0f;
    float upper_x = upper_radius;
    float upper_y = 0.0f;
    StripVertex *last = vertices + count - 2;

    if (angle < 0.0f)
        sine = -sine;
    stride = 0x8000 / steps;

    do {
        float s = (float)texture * (1.0f / 32768.0f);
        float next_lower_x;
        float next_upper_x;

        vertices[0].t = 0.0f;
        vertices[0].q = 1.0f;
        vertices[0].red = 128.0f;
        vertices[0].green = 128.0f;
        vertices[0].blue = 128.0f;
        vertices[0].alpha = 128.0f;
        vertices[0].s = s;
        vertices[0].x = lower_x;
        vertices[0].y = lower_y;
        vertices[0].z = -1.0f;
        vertices[0].w = 1.0f;

        vertices[1].s = s;
        vertices[1].t = 1.0f;
        vertices[1].q = 1.0f;
        vertices[1].red = 128.0f;
        vertices[1].green = 128.0f;
        vertices[1].blue = 128.0f;
        vertices[1].alpha = 128.0f;
        vertices[1].x = upper_x;
        vertices[1].y = upper_y;
        vertices[1].z = 1.0f;
        vertices[1].w = 1.0f;

        next_lower_x = cosine * lower_x - sine * lower_y;
        next_upper_x = cosine * upper_x - sine * upper_y;
        lower_y = cosine * lower_y + sine * lower_x;
        upper_y = cosine * upper_y + sine * upper_x;
        lower_x = next_lower_x;
        upper_x = next_upper_x;
        texture += stride;
        vertices += 2;
    } while (vertices != last);

    vertices[0].x = lower_x;
    vertices[0].z = -1.0f;
    vertices[0].s = 1.0f;
    vertices[0].t = 0.0f;
    vertices[0].q = 1.0f;
    vertices[0].red = 128.0f;
    vertices[0].green = 128.0f;
    vertices[0].blue = 128.0f;
    vertices[0].alpha = 128.0f;
    vertices[0].y = 0.0f;
    vertices[0].w = 1.0f;

    vertices[1].s = 1.0f;
    vertices[1].w = 1.0f;
    vertices[1].alpha = 128.0f;
    vertices[1].x = upper_x;
    vertices[1].t = 1.0f;
    vertices[1].q = 1.0f;
    vertices[1].red = 128.0f;
    vertices[1].green = 128.0f;
    vertices[1].blue = 128.0f;
    vertices[1].y = 0.0f;
    vertices[1].z = 1.0f;
}
