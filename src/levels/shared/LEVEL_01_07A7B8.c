/* Read the unsigned visit-state flag. */
typedef struct {
    unsigned char reserved[0x50];
    unsigned char enabled;
} LevelVisitState;

unsigned char func_07A7B8(const LevelVisitState *state)
{
    return state->enabled;
}
