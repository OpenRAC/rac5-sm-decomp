/*
 * USA LEVEL_02:0x0A3080. Fills a cylindrical strip with two vertices per step.
 * Pinned GCC with -mno-check-zero-division and GNU assembler emit 504 of
 * 544 bytes. All four links differ in 107 words, first at +0x10. Retry
 * with evidence for the call-spanning float lifetimes and vertex cursor,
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

void func_0A3080(StripVertex *vertices, int count, int steps)
{
    float angle = (1.0f / (float)steps) * 6.2831855f;
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);
    int stride;
    int texture = 0;
    float x = 1.0f;
    float y = 0.0f;
    StripVertex *last = vertices + count - 2;

    if (angle < 0.0f)
        sine = -sine;
    stride = 0x8000 / steps;

    do {
        float s = (float)texture * (1.0f / 32768.0f);
        float next_x;
        float next_y;

        vertices[0].t = 0.0f;
        vertices[0].q = 1.0f;
        vertices[0].red = 128.0f;
        vertices[0].green = 128.0f;
        vertices[0].blue = 128.0f;
        vertices[0].alpha = 128.0f;
        vertices[0].s = s;
        vertices[0].x = x;
        vertices[0].y = y;
        vertices[0].z = -1.0f;
        vertices[0].w = 1.0f;

        vertices[1].s = s;
        vertices[1].t = 1.0f;
        vertices[1].q = 1.0f;
        vertices[1].red = 128.0f;
        vertices[1].green = 128.0f;
        vertices[1].blue = 128.0f;
        vertices[1].alpha = 128.0f;
        vertices[1].x = x;
        vertices[1].y = y;
        vertices[1].z = 1.0f;
        vertices[1].w = 1.0f;

        next_x = cosine * x - sine * y;
        next_y = cosine * y + sine * x;
        texture += stride;
        vertices += 2;
        y = next_y;
        x = next_x;
    } while (vertices != last);

    vertices[0].s = 1.0f;
    vertices[0].z = -1.0f;
    vertices[0].t = 0.0f;
    vertices[0].q = 1.0f;
    vertices[0].red = 128.0f;
    vertices[0].green = 128.0f;
    vertices[0].blue = 128.0f;
    vertices[0].alpha = 128.0f;
    vertices[0].x = 1.0f;
    vertices[0].y = 0.0f;
    vertices[0].w = 1.0f;

    vertices[1].s = 1.0f;
    vertices[1].w = 1.0f;
    vertices[1].alpha = 128.0f;
    vertices[1].t = 1.0f;
    vertices[1].q = 1.0f;
    vertices[1].red = 128.0f;
    vertices[1].green = 128.0f;
    vertices[1].blue = 128.0f;
    vertices[1].x = 1.0f;
    vertices[1].y = 0.0f;
    vertices[1].z = 1.0f;
}
