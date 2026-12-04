/* USA LEVEL_04.REL:0x166208. Retained C candidate.
 * gnu-ee-trial-divpad/gnu-ee-trial -O2 -G0. 300/308 bytes, 71 differing
 * words, first at +0x4. Recover the addressable magnitude lifetime across
 * sqrtf and verify the descriptor's complete dispatcher contract.
 */
typedef struct {
    float x, y;
} Pair;

typedef struct {
    float speed;
    char pad04[8];
    float magnitude;
    Pair direction;
} State;

typedef struct {
    char pad00[0x20];
    float forward_x;
    char pad24[4];
    float forward_z;
    char pad2C[0x2C];
    State *state;
} Obj;

extern float sqrtf(float);

void func_166208(Obj *obj, void *owner, const Pair *impulse, const Pair *origin, unsigned int flags)
{
    State *state = obj->state;
    Pair across;
    Pair *direction = &state->direction;
    float magnitude;
    float along = obj->forward_x * impulse->x + obj->forward_z * impulse->y;
    float length_squared;

    state->speed += along;
    across.x = impulse->x + obj->forward_x * -along;
    across.y = impulse->y + obj->forward_z * -along;
    magnitude = state->magnitude;
    direction->x = across.x + direction->x * magnitude;
    direction->y = across.y + direction->y * magnitude;
    length_squared = direction->x * direction->x + direction->y * direction->y;
    magnitude = 0.0f;
    if (!(length_squared < 0.0000002384185791015625f)) {
        float inv;
        magnitude = sqrtf(length_squared);
        inv = 1.0f / magnitude;
        direction->x *= inv;
        direction->y *= inv;
    }
    state->magnitude = magnitude;
}
