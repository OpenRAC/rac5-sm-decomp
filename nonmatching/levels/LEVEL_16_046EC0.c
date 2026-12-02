/* LEVEL_16.REL USA 0x046EC0.
 * Isolated pinned route, GNU EE assembler. 308/304 linked bytes, 67 unequal words, first +0x1C.
 * Recover the result and short vector lifetimes from the single-player variant and then test the multiplayer timing constants.
 */
typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[0xE4];
    float acceleration;
    char pad124[0x94];
    float velocity;
} Object;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0x12];
} Hit;

extern float D_001DE404;
extern int func_01E480(float range, float *height, Hit *hit,
                       float *position, int flags, int mode);

int func_046EC0(Object *object)
{
    float position[3];
    Hit hit;
    float height[4];
    float floor_height;
    float y;
    float velocity;
    unsigned int i;

    position[0] = object->position[0];
    position[1] = object->position[1] + 0.75f;
    position[2] = object->position[2];
    if ((unsigned char)func_01E480(position[1] - D_001DE404, height, &hit, position, 0x78, 0))
        floor_height = height[0];
    else
        floor_height = position[1] - 100.0f;

    y = object->position[1];
    velocity = object->velocity;
    for (i = 0; (float)i < 6.0000005f; i++) {
        velocity += object->acceleration;
        if (velocity < -0.6f)
            velocity = -0.6f;
        y += velocity;
    }
    return y <= floor_height;
}
