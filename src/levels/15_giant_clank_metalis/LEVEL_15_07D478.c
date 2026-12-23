/* RAC5 role
 * Symbol: func_07D478
 * Name: DRAW_RunPreRenderQueue
 * Kind: descriptive
 * Subsystem: Graphics / Draw command queue
 * Confidence: high
 * Behavior: Runs the queued calls of one draw context. It sorts the queue,
 *   stores the bit of the context in D_0014B0F4, and calls the function of
 *   every record with a view of the context and the argument of the record.
 *   The layers 20 to 23 would select the second view; the index is limited to
 *   the first one, so every call gets the first view.
 * Evidence: The 0x170C-byte records of D_001B2FB0 with two views of 0xE4
 *   bytes are the ones that the main executable's DRAW_GetRenderContext__FUib
 *   returns; the 20-byte calls start at 0x1C8 and their number is at 0xBC8.
 *   qsort uses func_07D408 as the comparison. Its twin in the main executable
 *   stands at 0x01E790B0. Why the second view is not used here is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07D478, LEVEL_21.REL + 0x07D478; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x07D478 */
typedef struct {
    char pad_00[0xE4];
} DrawView;

typedef struct {
    unsigned int key;
    int pad_04;
    int pad_08;
    void (*callback)(DrawView *view, void *argument);
    void *argument;
} DrawCall;

typedef struct {
    DrawView views[2];
    DrawCall queue[0x80];
    unsigned int queue_count;
    char pad_BCC[0xB40];
} DrawContext;

/* The queue is run with the first view only. */
#define LAST_VIEW 0

extern DrawContext D_001B2FB0[];
extern unsigned int D_0014B0F4;

extern int func_07D408(const void *a, const void *b);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));

static __inline__ int IsOverlay(unsigned int layer)
{
    return layer >= 20 && layer < 24;
}

/*
 * The overlay layers would select the second view; the index is limited to the last one that this queue has.
 * Retail executes the step: sltiu tests the layer, bnel tests the index and daddu from $zero sets it back.
 */
static __inline__ unsigned char ViewOfLayer(unsigned int layer)
{
    unsigned int view = IsOverlay(layer);

    if (view > LAST_VIEW)
        return LAST_VIEW;
    return view;
}

static __inline__ DrawCall *GetQueue(unsigned int context)
{
    return D_001B2FB0[context].queue;
}

static __inline__ unsigned int *GetQueueCount(unsigned int context)
{
    return &D_001B2FB0[context].queue_count;
}

static __inline__ DrawView *GetViews(unsigned int context)
{
    return D_001B2FB0[context].views;
}

void func_07D478(int context)
{
    DrawCall *call;
    DrawCall *end;
    DrawView *views;

    qsort(GetQueue(context), *GetQueueCount(context), sizeof(DrawCall), func_07D408);
    call = GetQueue(context);
    views = GetViews(context);
    end = call + *GetQueueCount(context);
    D_0014B0F4 = 1 << context;
    while (call != end) {
        call->callback(&views[ViewOfLayer(call->key >> 27)], call->argument);
        call++;
    }
}
