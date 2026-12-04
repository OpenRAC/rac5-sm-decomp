/*
 * USA LEVEL_18:0485C8 scalar accumulation alternative.
 * The pinned profile and GNU EE assembler emit 224 of 252 bytes for the
 * strict link, with 61 differing words starting at +0x00. The three local
 * delta stores disappear with this form. Reopen to test accumulator and
 * probe aliasing without the local aggregate.
 */

typedef float Axis[4];

typedef struct Object {
    char pad00[0x30];
    float position[4];
    char pad40[0xA64];
    float correction[3];
} Object;

extern int func_0FC128(float *point, float radius, float *center, float *extents,
                       float *axis0, float *axis1, float *axis2, float axis_length_squared);

void func_0485C8(Object *object, float *center, float *extents, Axis *axes)
{
    Axis point[2];
    float len2;
    float dx, dy, dz;

    point[0][0] = object->position[0];
    len2 = (axes[0][0] * axes[0][0] + axes[0][1] * axes[0][1])
           + axes[0][2] * axes[0][2];
    point[0][1] = object->position[1] + 0.75f;
    point[0][2] = object->position[2];
    point[1][0] = point[0][0];
    point[1][1] = point[0][1];
    point[1][2] = point[0][2];
    if ((unsigned char)func_0FC128(point[0], 0.4f, center, extents,
                                  axes[0], axes[1], axes[2], len2)) {
        dx = point[0][0] - point[1][0];
        dy = point[0][1] - point[1][1];
        dz = point[0][2] - point[1][2];
        object->correction[0] += dx;
        object->correction[1] += dy;
        object->correction[2] += dz;
    }
}
