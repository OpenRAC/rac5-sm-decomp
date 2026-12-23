/* RAC5 role
 * Symbol: func_01E790B0
 * Name: DRAW_RunPreRenderQueue
 * Kind: descriptive
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Runs the queued pre-render calls of one draw context. It sorts
 *   the queue, stores the bit of the context in g_draw_applyView, and calls
 *   the function of every record with a view of the context and the argument
 *   of the record. The layer in the top five bits of the key is tested against
 *   20 to 23, but every layer gets the first view.
 * Evidence: DRAW_PostUpdate__FUi calls this function before it sorts the
 *   meshes. The two views of 0xE4 bytes at 0x78 are the ones that
 *   DRAW_GetRenderContext__FUib returns. qsort uses func_01E79040 as the
 *   comparison. Why the layer is tested is not known.
 * Scope: SCUS_976.15, BOOT 0x01E790B0, one placement
 */

/* USA boot 0x01E790B0, 228 bytes. */
typedef struct {
    unsigned char opaque[0xE4];
} DrawView;

typedef struct {
    unsigned int key;
    unsigned short depth;
    unsigned char kind;
    unsigned char opaque_7;
    unsigned short index;
    unsigned short opaque_a;
    void (*callback)(DrawView *view, void *argument);
    void *argument;
} DrawPreRender;

typedef struct {
    unsigned char opaque_0[0x78];
    DrawView views[2];
    DrawPreRender queue[128];
    int queue_count;
    unsigned char opaque_c44[0xAC8];
} DrawContext;

typedef char DrawContext_size[sizeof(DrawContext) == 0x170C ? 1 : -1];

extern DrawContext D_01F67E50[];
extern int g_draw_applyView;
extern int func_01E79040(const void *left, const void *right);
extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *, const void *));

static __inline__ int IsOverlay(unsigned int layer)
{
    return layer - 20 < 4;
}

/* Every layer uses the first view: the overlay layers by the test, the others because the test is zero. */
static __inline__ unsigned char ViewOfLayer(unsigned int layer)
{
    int overlay = IsOverlay(layer);

    if (overlay)
        return 0;
    return overlay;
}

static __inline__ DrawPreRender *GetQueue(unsigned int context)
{
    return D_01F67E50[context].queue;
}

static __inline__ int *GetQueueCount(unsigned int context)
{
    return &D_01F67E50[context].queue_count;
}

static __inline__ DrawView *GetViews(unsigned int context)
{
    return D_01F67E50[context].views;
}

void func_01E790B0(unsigned int context)
{
    DrawPreRender *item;
    DrawPreRender *end;
    DrawView *views;

    qsort(GetQueue(context), *GetQueueCount(context), sizeof(DrawPreRender), func_01E79040);
    item = GetQueue(context);
    views = GetViews(context);
    end = item + *GetQueueCount(context);
    g_draw_applyView = 1 << context;
    while (item != end) {
        item->callback(&views[ViewOfLayer(item->key >> 27)], item->argument);
        item++;
    }
}
