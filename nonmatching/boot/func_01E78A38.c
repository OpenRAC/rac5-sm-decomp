/* Derive the drawing viewport transform from its source matrix. */
typedef struct {
    float transformed[4][4];
    unsigned char other[0x40];
    float source[4][4];
    float x_offset, y_offset, depth_offset;
    float half_width, half_height, x_scale, y_scale;
    unsigned int other_dc;
    unsigned int flags;
} DrawViewport;

void func_01E78A38(float depth_offset, float x_scale, float y_scale,
                   DrawViewport *viewport, int x, int y, int width, int height,
                   int origin_x, int origin_y, unsigned int flags)
{
    float half_height = (float)(height >> 1);
    float half_width = (float)(width >> 1);
    float invert_y = -half_height;
    const float depth_scale = 8388607.5f;
    float (*out)[4] = viewport->transformed;
    float (*in)[4] = viewport->source;

    viewport->x_offset = (float)(int)((unsigned int)x - (unsigned int)origin_x);
    viewport->y_offset = (float)(int)((unsigned int)y - (unsigned int)origin_y);
    out[2][1] = invert_y * in[2][1];
    viewport->depth_offset = depth_offset + depth_scale;
    viewport->x_scale = half_width * x_scale;
    viewport->y_scale = half_height * y_scale;
    out[0][0] = half_width * in[0][0];
    out[1][0] = half_width * in[1][0];
    out[2][0] = half_width * in[2][0];
    out[3][0] = half_width * in[3][0];
    out[0][1] = invert_y * in[0][1];
    out[1][1] = invert_y * in[1][1];
    out[3][1] = invert_y * in[3][1];
    out[0][2] = in[0][2] * -depth_scale;
    out[1][2] = in[1][2] * -depth_scale;
    out[2][2] = in[2][2] * -depth_scale;
    out[0][3] = in[0][3];
    out[3][2] = in[3][2] * -depth_scale;
    viewport->half_width = half_width;
    viewport->half_height = half_height;
    out[1][3] = in[1][3];
    viewport->flags = flags;
    out[2][3] = in[2][3];
    out[3][3] = in[3][3];
}
