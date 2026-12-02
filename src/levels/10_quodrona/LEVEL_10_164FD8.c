/* Refresh the object's linked joint transform when it has a matrix. */
typedef struct {
    char unknown_00[0x4C];
    void *joint_matrix;
} JointState;

typedef struct {
    char unknown_00[0x58];
    JointState *state;
} Actor;

extern float func_07D5E8(void *, void *, int);

void func_164FD8(void *argument)
{
    Actor *actor = argument;
    void *matrix = actor->state->joint_matrix;

    if (matrix != 0)
        func_07D5E8(actor, matrix, 0x25);
}
