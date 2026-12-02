/* USA LEVEL_01.REL at 0x1ACA68.
 * The 316-byte body uses gnu-ee-trial. The local call at +0x60 varies
 * by placement. The following alignment word is outside the function.
 * Reopen after reviewing the accepted-caller bindings and the
 * float-forwarding declarations, then run the full level gate.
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

int func_1ACA68(MovingObject *self, MoveResult *result, const float *direction,
    float distance, MovingObject *other)
{
    float origin[3];

    copy_position(origin, self->position);
    if ((func_021F00(&result->distance, result, origin, direction, 0x28, 0, 0,
        distance) & 0xFF) != 0) {
        if (result->mode != 2 || (result->owner != self && result->owner != other)) {
            add_scaled(result->position, origin, direction, result->distance);
            return 1;
        }
    }
    add_scaled(self->position, origin, direction, distance);
    return 0;
}
