/*
 * USA SCUS_976.15 boot ExpandBink at 0x01EAB048.
 * 592-byte retail body, measured with pinned -O2 -G0 and the pinned GNU
 * assembler.
 * The isolated SN link has no differing bytes.
 * BinkDoFrame supplies the allocated scratch storage, the byte offset used
 * within it and the decoder table record. Keep the table layout opaque
 * until its members and lifetimes are recovered.
 */

typedef struct {
    void *plane0;
    int pitch0;
    unsigned int reserved08;
    void *plane1;
    int pitch1;
    unsigned int reserved14;
    void *plane2;
    int pitch2;
    unsigned int reserved20;
    void *alpha;
    int alpha_pitch;
    unsigned int reserved2c;
} BinkPlaneSet;

typedef struct {
    unsigned int reserved00;
    unsigned int width;
    unsigned int height;
    unsigned int chroma_width;
    unsigned int chroma_height;
    unsigned int current;
    unsigned int reserved18;
    BinkPlaneSet sets[2];
} BinkExpandState;

typedef struct BinkExpandTables BinkExpandTables;

extern const unsigned char *func_1EA9860(void *dst, const void *reference,
    unsigned int width, unsigned int height, int pitch, const unsigned char *input,
    unsigned int key_frame, unsigned char *scratch, unsigned int scratch_offset,
    int plane, BinkExpandTables *tables, unsigned int flags, unsigned int *output_count);

unsigned int ExpandBink(BinkExpandState *state, unsigned char *scratch,
                        unsigned int scratch_offset, const unsigned char *input,
                        unsigned int key_frame, BinkExpandTables *tables,
                        unsigned int flags, unsigned int stream_flags)
{
    unsigned int previous = state->current;
    unsigned int new_index = previous ^ 1;
    unsigned int current;
    unsigned int output;
    const unsigned char *next;

    if (state->sets[new_index].plane0)
        state->current = new_index;
    current = state->current;
    output = 0;

    if (stream_flags & 0x100000) {
        if (flags & 0x100000) {
            func_1EA9860(state->sets[current].alpha, state->sets[previous].alpha,
                         state->width, state->height, state->sets[previous].alpha_pitch,
                         input + 4, key_frame, scratch, scratch_offset, 1, tables, flags, &output);
        }
        input += *(const unsigned int *)input;
    }
    if (!(flags & 0x8000))
        input += 4;

    output = 0;
    next = func_1EA9860(state->sets[current].plane0, state->sets[previous].plane0,
                        state->width, state->height, state->sets[previous].pitch0,
                        input, key_frame, scratch, scratch_offset, 1, tables, flags, &output);
    if (!(flags & 0x8000))
        next = input + *(const unsigned int *)(input - 4) - 4;

    output >>= 2;
    if (!(flags & 0x20000)) {
        next = func_1EA9860(state->sets[current].plane1, state->sets[previous].plane1,
                            state->chroma_width, state->chroma_height, state->sets[previous].pitch1,
                            next, key_frame, scratch, scratch_offset, 2, tables, flags, &output);
        output = 0;
        func_1EA9860(state->sets[current].plane2, state->sets[previous].plane2,
                     state->chroma_width, state->chroma_height, state->sets[previous].pitch2,
                     next, key_frame, scratch, scratch_offset, 2, tables, flags, &output);
    }
    return output;
}
