/* USA LEVEL_01.REL at 0x1A4C08. Retained nonmatching body.
 * gnu-ee-trial, gnu-ee-trial assembler. SN links 320 bytes
 * versus 320 retail bytes, with 2 differing words (previously 72).
 * The first difference is +0x50.
 * Reopen: Recover the Y temporary's lifetime in the initial position copy.
 */

typedef struct {
    char pad[0x30];
    float position[3];
} MovingObject;

typedef struct {
    char pad[0x10];
    MovingObject *owner;
    int mode;
    float position[3];
    float distance;
} MoveResult;

extern int func_021F00(float *distance, MoveResult *result,
    const float *origin, const float *direction, int flags, int filter,
    MovingObject *ignored, float max_distance);

static __inline__ void copy_position(float *destination, const float *source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
}

static __inline__ void add_scaled(float *destination, const float *origin,
    const float *direction, float distance)
{
    destination[0] = origin[0] + direction[0] * distance;
    destination[1] = origin[1] + direction[1] * distance;
    destination[2] = origin[2] + direction[2] * distance;
}

int func_1A4C08(MovingObject *self, MoveResult *result, const float *direction,
    float distance, MovingObject *other)
{
    float origin[3];

    result->mode = 0;
    copy_position(origin, self->position);
    if (((unsigned char)func_021F00(&result->distance, result, origin, direction, 0x28, 0, 0,
        distance)) != 0) {
        if (result->mode != 2 || (result->owner != self && result->owner != other)) {
            add_scaled(result->position, origin, direction, result->distance);
            return 1;
        }
    }
    add_scaled(self->position, origin, direction, distance);
    return 0;
}
