/* LEVEL_18.REL:0x1727A8, 268-byte body.
 * Advances the position and applies the floor correction on the original timer and height conditions.
 * pinned links 240 bytes with 63 differing words,
 * beginning at +0x0.
 * Recover the vector temporary lifetimes and stack materialization around the floor correction.
 */
struct Motion {
    char pad00[0x44];
    float velocity[3];
    float height;
    char pad54[0x0c];
    float floor_height;
};

struct Object {
    char pad00[0x30];
    float position[3];
    char pad3c[9];
    unsigned char state;
    char pad46[0x12];
    struct Motion *motion;
};

extern int func_18F300(struct Object *);
extern void func_172648(struct Object *);

void func_1727A8(struct Object *object)
{
    struct Motion *motion = object->motion;
    float step[3];

    step[0] = motion->velocity[0] * 0.0333333351f;
    step[1] = motion->velocity[1] * 0.0333333351f;
    step[2] = motion->velocity[2] * 0.0333333351f;
    motion->height -= step[1];

    object->position[0] += step[0];
    object->position[1] += step[1];
    object->position[2] += step[2];
    motion->velocity[1] += -0.3266666829586029f;

    if (!func_18F300(object) && motion->floor_height <= motion->height) {
        float correction = motion->height - motion->floor_height;
        object->state = 2;
        object->position[1] += correction;
        func_172648(object);
    }
}
