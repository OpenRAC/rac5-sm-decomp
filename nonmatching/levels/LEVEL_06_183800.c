/* USA LEVEL_06.REL 0x183800, 356 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * 344/356 bytes, 80 differing words, first word +0x18.
 * Recover the allocator call contract for the live t0 values or establish why the call sites materialize them.
 */
typedef struct {
    unsigned int flags;
    char pad04[4];
    unsigned int color;
    char pad0C[0xC];
    float scale;
    unsigned int end_color;
    char pad20[0xC];
    float width;
} Request;

typedef struct {
    Request *first;
    Request *second;
    Request *fourth;
    Request *third;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
    char pad5C[0x14];
    unsigned int timer;
} Obj;

typedef struct {
    char pad00[0x1C];
    unsigned short fourth;
    char pad1E[0x16];
    unsigned short first_and_second;
    char pad36[0x5E];
    unsigned short third;
} RequestIds;

extern RequestIds D_284B40;
extern void *func_08C818(int a, int b, unsigned int id, int kind);
extern void *func_08C5D8(int a, int b, unsigned int id, int kind);

int func_183800(Obj *obj)
{
    RequestIds *ids = &D_284B40;
    State *state = obj->state;
    Request *request;

    request = func_08C818(0, 1, ids->first_and_second, 1);
    if (!request)
        return 0;
    request->end_color = 0xFFFFFFFFU;
    request->width = 0.025f;
    request->color = 0xFFFFFFFFU;
    request->flags = 0;
    request->scale = 0.05f;
    state->first = request;

    request = func_08C818(0, 1, ids->first_and_second, 1);
    if (!request)
        return 0;
    request->width = 0.05f;
    request->scale = 0.1f;
    request->color = 0xFFFFFF00U;
    request->end_color = 0xFFFFFF00U;
    request->flags = 0;
    state->second = request;

    request = func_08C5D8(0, 1, ids->third, 1);
    if (!request)
        return 0;
    request->color = 0xFFFFFF00U;
    request->flags = 0;
    request->scale = 0.0f;
    state->third = request;

    request = func_08C818(0, 1, ids->fourth, 1);
    if (!request)
        return 0;
    request->flags = 0;
    request->end_color = 0x55FFFFFFU;
    request->color = 0x55FFFFFFU;
    state->fourth = request;
    obj->timer = 0;
    return 1;
}
