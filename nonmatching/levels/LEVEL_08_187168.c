/*
 * Exact isolated links at Dayni Moon 187168 and 16D8C0 (48 bytes each).
 * Reuse the accepted callback definition after reviewing its translation unit boundary.
 */
/* Dayni Moon's contact classifier tests the first float in the object's state.
 * The accepted callback at 0x16D8C0 implements the same threshold test.
 */
typedef struct {
    float level;
} ContactState;

typedef struct {
    char pad00[0x58];
    ContactState *state;
} ContactObject;

int func_187168(ContactObject *object)
{
    return object->state->level >= 0.16666667f;
}
