/* USA LEVEL_02.REL 0x19F808, 396-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 376 bytes, 98 differing words, first at +0x0.
 * The color conversion and clamp control flow schedule differ from
 * retail, including the temporary spill layout.
 * To reopen, trace the original clamp helper and confirm signed R5900
 * float-to-word lowering at each color lane.
 */

typedef struct {
    char pad[8];
    float transition;
    char gap[0xc];
    unsigned char red, green, blue;
} State;

typedef struct {
    char pad[0x54];
    State *state;
    char gap[0x10];
    unsigned int color;
} Object;

void func_19F808(Object *object, int advance)
{
    State *state = object->state;
    float *value;

    if (advance) {
        float upper = 1.0f;
        if (state->transition >= upper)
            return;
        state->transition += 0.049999747425317764f;
        value = state->transition > upper ? &upper : &state->transition;
        state->transition = *value;
    } else {
        float lower = 0.0f;
        if (state->transition <= lower)
            return;
        state->transition -= 0.049999747425317764f;
        value = state->transition < lower ? &lower : &state->transition;
        state->transition = *value;
    }

    object->color = (object->color & 0xff00ffffu) |
        ((unsigned int)(state->blue + (int)(-state->blue * state->transition)) << 16);
    object->color = (object->color & 0xffff00ffu) |
        ((unsigned int)(state->green + (int)((255 - state->green) * state->transition)) << 8);
    object->color = (object->color & 0xffffff00u) |
        (unsigned int)(state->red + (int)(-state->red * state->transition));
}
