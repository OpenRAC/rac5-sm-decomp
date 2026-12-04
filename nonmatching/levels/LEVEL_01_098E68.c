/*
 * USA LEVEL_01.REL candidate [0x098E68, 0x098FCC).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 340 / 356 bytes.
 * First differing word at +0x4.
 * Recover the display slot type and compare how matrix and coordinate
 * lifetimes span both pack-and-store sequences.
 */
struct Slot {
    float output[4][4];
    float auxiliary[4][4];
    float input[4][4];
    float x;
    float y;
    float depth;
    float half_width;
    float half_height;
    float horizontal;
    float vertical;
    unsigned int reserved;
    int index;
};

void func_098E68(struct Slot *slot, float depth, float horizontal, float vertical,
                 int left, int top, int width, int height, int x_origin,
                 int y_origin, int index)
{
    float half_height = (float)(height >> 1);
    float half_width = (float)(width >> 1);
    float y_scale = -half_height;
    float z_scale = -8388607.5f;
    float x = (float)(left - x_origin);
    float y = (float)(top - y_origin);
    float y1 = y_scale * slot->input[0][1];
    float y2 = y_scale * slot->input[1][1];
    float y3 = y_scale * slot->input[2][1];
    float y4 = y_scale * slot->input[3][1];
    float x1 = half_width * slot->input[0][0];
    float x2 = half_width * slot->input[1][0];
    float x3 = half_width * slot->input[2][0];
    float x4 = half_width * slot->input[3][0];
    float z1 = slot->input[0][2] * z_scale;
    float z2 = slot->input[1][2] * z_scale;
    float z3 = slot->input[2][2] * z_scale;
    float z4 = slot->input[3][2] * z_scale;
    float w1 = slot->input[0][3];
    float w2 = slot->input[1][3];

    slot->x = x;
    slot->y = y;
    slot->output[2][1] = y3;
    slot->depth = depth + 8388607.5f;
    slot->horizontal = half_width * horizontal;
    slot->vertical = half_height * vertical;
    slot->output[0][0] = x1;
    slot->output[1][0] = x2;
    slot->output[2][0] = x3;
    slot->output[3][0] = x4;
    slot->output[0][1] = y1;
    slot->output[1][1] = y2;
    slot->output[3][1] = y4;
    slot->output[0][2] = z1;
    slot->output[1][2] = z2;
    slot->output[2][2] = z3;
    slot->output[0][3] = w1;
    slot->output[3][2] = z4;
    slot->half_width = half_width;
    slot->half_height = half_height;
    slot->output[1][3] = w2;
    slot->index = index;
    slot->output[2][3] = slot->input[2][3];
    slot->output[3][3] = slot->input[3][3];
}
