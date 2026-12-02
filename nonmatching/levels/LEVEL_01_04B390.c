/* USA LEVEL_01.REL:0x04B390, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 308/304 bytes, 67 differing words, first difference +0x1c.
 * Isolated links reproduced the complete body at 0/15 placements.
 * Reopen: Check the five related multiplayer leads and their constants with the coordinator, then recover the projection loop's register lifetimes and local bindings.
 * No matching credit.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float normal[3];
    unsigned short flags;
    unsigned char pad0e[0x12];
} Hit;

typedef struct {
    unsigned char pad00[0x30];
    Vec4 position;
    unsigned char pad40[0x120 - 0x40];
    float acceleration;
    unsigned char pad124[0x1b8 - 0x124];
    float speed;
} Actor;

extern float D_0022F704;
extern int func_020570(float distance, Vec4 *height, Hit *hit, Vec4 *position,
                       int mask, int flags);

int func_04B390(const Actor *actor)
{
    Vec4 position;
    Hit hit;
    Vec4 height;
    float bottom;
    float predicted;
    float speed;
    unsigned int i;

    position.x = actor->position.x;
    position.y = actor->position.y + 0.75f;
    position.z = actor->position.z;
    if ((unsigned char)func_020570(position.y - D_0022F704, &height, &hit,
                                    &position, 0x78, 0))
        bottom = height.x;
    else
        bottom = position.y - 100.0f;

    predicted = actor->position.y;
    speed = actor->speed;
    for (i = 0; (float)i < 12.00000095367431640625f; ++i) {
        speed += actor->acceleration;
        if (speed < -0.38f)
            speed = -0.38f;
        predicted += speed;
    }

    return predicted <= bottom;
}
