/* Clear both tables in the actor state block. */
typedef struct {
    unsigned char first[0x3E0];
    unsigned char second[0x3E0];
} StateTables;

typedef struct {
    unsigned char pad00[0x58];
    StateTables *state;
} Obj;

extern void *memset(void *destination, int value, unsigned int size);

void func_1B2148(void *context)
{
    Obj *obj = context;
    StateTables *state = obj->state;

    memset(state->first, 0, sizeof(state->first));
    memset(state->second, 0, sizeof(state->second));
}
