/* RAC5 role
 * Symbol: func_099540
 * Name: DRAW_FlushSlotCommands
 * Kind: descriptive
 * Subsystem: Graphics / Draw command queue
 * Confidence: high
 * Behavior: Runs the queued draw commands of one render slot. It sorts the
 *   commands of the slot, stores the bit of the slot number in D_001F6474,
 *   and then calls the handler of every command with a render context of
 *   the slot and the argument of the command. The layer in the top five
 *   bits of the key is tested against 20 to 23, but every layer gets the
 *   first context.
 * Evidence: The 0x170C-byte records of D_0029AF70 with two contexts of 0xE4
 *   bytes are the ones DRAW_GetRenderContext uses; the 20-byte commands
 *   start at 0x1C8 and their number is at 0xBC8. qsort uses func_099470 as
 *   the comparison. What D_001F6474 is used for elsewhere was not checked,
 *   and the name is descriptive.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x099540; 20 USA placements
 */

/* USA LEVEL_01.REL:0x099540, 228 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 228 bytes, all equal. No matching credit.
 * Remaining difference: none in the bytes, the source is not accepted: retail tests the
 * layer (sltiu, bnel) although both results lead to context 0, and only a helper that
 * returns zero on both paths keeps the test. What the original chose there is not known.
 * Reopen with evidence of the two contexts, for example another build of the game.
 */
/* LEVEL_01:0x099540 -- sorts the draw commands of one render slot and runs the handler of each with its render context. */
typedef struct RenderContext RenderContext;

typedef struct {
    unsigned int key;
    int pad_04;
    int pad_08;
    void (*handler)(RenderContext *context, void *argument);
    void *argument;
} DrawCommand;

typedef struct {
    char contexts[2][0xE4];
    DrawCommand commands[0x80];
    unsigned int count;
    char pad_BCC[0xB40];
} RenderSlot;

extern RenderSlot D_0029AF70[];
extern unsigned int D_001F6474;

extern int func_099470(const void *a, const void *b);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));

static __inline__ int IsLateLayer(unsigned int layer)
{
    return layer - 0x14 < 4;
}

/* Every layer uses the first context: the late layers by the test, the others because the test is zero. */
static __inline__ unsigned char UsesSecondContext(unsigned int layer)
{
    int late = IsLateLayer(layer);

    if (late)
        return 0;
    return late;
}

static __inline__ DrawCommand *GetCommands(unsigned int slot)
{
    return D_0029AF70[slot].commands;
}

static __inline__ unsigned int *GetCount(unsigned int slot)
{
    return &D_0029AF70[slot].count;
}

static __inline__ char *GetContexts(unsigned int slot)
{
    return (char *)&D_0029AF70[slot];
}

void func_099540(unsigned int slot)
{
    DrawCommand *command;
    DrawCommand *end;
    char *contexts;

    qsort(GetCommands(slot), *GetCount(slot), sizeof(DrawCommand), func_099470);
    command = GetCommands(slot);
    contexts = GetContexts(slot);
    end = command + *GetCount(slot);
    D_001F6474 = 1 << slot;
    while (command != end) {
        command->handler((RenderContext *)(contexts + UsesSecondContext(command->key >> 27) * 0xE4), command->argument);
        command++;
    }
}
