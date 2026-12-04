typedef struct {
    unsigned char pad_00[0xB4];
    float scale;
    unsigned char pad_B8[8];
    float secondary_scale;
    float x_offset;
    float y_offset;
} State;

typedef struct {
    unsigned char pad_00[0x20];
    float x;
    unsigned char pad_24[4];
    float y;
    unsigned char pad_2C[0x2C];
    State *state;
} Actor;

void func_1650E8(const Actor *actor, float *out)
{
    const State *state = actor->state;
    float scale = state->scale;
    float x = scale * actor->x;
    float y;
    float secondary;

    out[0] = x;
    y = scale * actor->y;
    out[1] = y;
    secondary = state->secondary_scale;
    out[0] = x + state->x_offset * secondary;
    out[1] = y + state->y_offset * secondary;
}
