/* Update flags on a live crate part. */
typedef struct {
    unsigned short index;
    unsigned char pad02;
    unsigned char pool;
} PartHandle;

typedef struct {
    char pad00[0x44];
    PartHandle part;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Object;

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} Part;

typedef struct {
    char pad00[0x64];
    Part *parts;
} PartPool;

extern PartPool D_00246BF8[2];

void func_1BEC38(Object *object, int keep, int set)
{
    State *state = object->state;
    PartHandle *handle = &state->part;

    if (handle->index != 0xFFFF) {
        Part *part = &D_00246BF8[handle->pool].parts[state->part.index];
        part->flags = (part->flags & keep) | set;
    }
}
