/*
 * USA LEVEL_01:0x098970, DRAW_AllocNextMesh.
 * Pinned GCC and GNU assembler emit 776 of 796 bytes. The first linked
 * difference is the frame setup at +0x00. Retry with a supported packet
 * type that accounts for the terminal quadword's lifetime, then check
 * the local builder and data bindings in every module.
 */
typedef unsigned int Quadword __attribute__((mode(TI)));

union QWdata;
struct Matrix43;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VifVector;

typedef struct {
    unsigned int flags;
    const struct Matrix43 *matrix;
    float bias[2];
    float scale[2];
    unsigned char color[4];
} DrawState;

typedef struct {
    unsigned int key;
    unsigned short depth;
    unsigned char kind;
    unsigned char state_flags;
    unsigned short index;
    unsigned short count;
    void *data;
    unsigned char *state_packet;
} DrawEntry;

typedef struct {
    unsigned char unknown_00[0x28];
    DrawEntry *entries;
    unsigned char unknown_2c[0x170C - 0x2C];
} DrawContext;

extern DrawContext D_0029AEF8[];
extern unsigned char *D_0029C608[];
extern int D_0029C610[];
extern DrawEntry *D_0029C618[];
extern DrawEntry *D_0029C620[];
extern const VifVector D_002109D8;
extern const VifVector D_002109E8;

extern union QWdata *func_0A1A20(union QWdata *packet, int slot,
                                 const struct Matrix43 *matrix, int end);
extern union QWdata *func_0A1968(union QWdata *packet, unsigned int address,
                                 VifVector *vectors, unsigned int count);

int func_098970(void *data, int count, unsigned int key, int kind,
                int depth, const DrawState *state, unsigned int context)
{
    DrawEntry *entry = D_0029C618[context];
    unsigned int flags;
    int required;
    unsigned char *packet = 0;
    unsigned char *out;
    VifVector vector __attribute__((aligned(16)));

    if (entry >= D_0029C620[context])
        return 0;

    D_0029C618[context] = entry + 1;
    entry->key = key;
    entry->depth = depth >> 8;
    entry->kind = kind;
    entry->count = count;
    entry->data = data;
    entry->index = (entry + 1) - D_0029AEF8[context].entries;

    if (state == 0) {
        entry->state_packet = 0;
        entry->state_flags = 0;
        return 1;
    }

    entry->state_flags = state->flags;
    flags = state->flags;
    if (flags != 0) {
        required = flags & 1 ? 0x74 : 4;
        if (flags & 6)
            required += 0x40;
        if (flags & 8)
            required += 0x40;

        if (D_0029C610[context] >= required) {
            packet = (unsigned char *)(((unsigned int)D_0029C608[context] + 3) & ~3U);
            out = packet;
            if (flags & 1)
                out = (unsigned char *)func_0A1A20((union QWdata *)out, 2, state->matrix, 0);

            if (flags & 6) {
                vector = D_002109D8;
                if (flags & 2) {
                    vector.z = state->bias[0];
                    vector.w = state->bias[1];
                    vector.x = state->scale[0];
                    vector.y = state->scale[1];
                }
                out = (unsigned char *)func_0A1968((union QWdata *)out, 0x14, &vector, 1);
            }

            if (flags & 8) {
                vector = D_002109E8;
                vector.w = (float)state->color[3] * (1.0f / 256.0f);
                vector.x = (float)state->color[0] * (1.0f / 256.0f);
                vector.y = (float)state->color[1] * (1.0f / 256.0f);
                vector.z = (float)state->color[2] * (1.0f / 256.0f);
                out = (unsigned char *)func_0A1968((union QWdata *)out, 0x15, &vector, 1);
            }

            *(Quadword *)out = 0x60000000;
            out += 16;
            {
                int consumed = out - D_0029C608[context];
                D_0029C608[context] = out;
                D_0029C610[context] -= consumed;
            }
        }
    }

    entry->state_packet = packet;
    return 1;
}
