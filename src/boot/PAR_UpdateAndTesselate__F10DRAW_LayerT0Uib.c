/* RAC5 role
 * Symbol: PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib
 * Name: PAR_UpdateAndTesselate
 * Kind: recovered
 * Subsystem: Particles / Drawing
 * Confidence: high
 * Behavior: Updates and draws every particle system whose layer, the top
 *   five bits of its material, lies between two limits, for one view. Sorts
 *   the system list first when needed, aligns the vertex write position to the
 *   vertex format, calls the update function of the system for each of its
 *   groups and joins the written vertices to the current mesh or allocates a
 *   new one. The last argument is not read.
 * Evidence: The mangled boot symbol names the function and its parameters.
 *   func_1E7A3E0 sorts the list, DRAW_GetRenderContext__FUib returns the
 *   context of the view, DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi
 *   opens a mesh, and g_draw_vertSize and g_draw_vertAlign are indexed by the
 *   vertex format. The purpose of layers 20 to 23, which use the second
 *   context, is not known.
 * Scope: SCUS_976.15, BOOT 0x01E7B188, one placement
 */

/* USA boot 0x01E7B188, 1484 bytes. */
typedef struct PAR_Unit PAR_Unit;
typedef struct PAR_Group PAR_Group;

struct PAR_Group {
    PAR_Unit *units_previous;
    PAR_Unit *units_next;
    PAR_Group *next;
    PAR_Group *previous;
    char pad10[4];
};

typedef struct {
    void *context;
    unsigned short width;
    unsigned short height;
} PAR_UpdateAndTesselateContext;

typedef int (*PAR_UpdateFunction)(void *vertices, int capacity, const PAR_Group *group,
                                  const PAR_UpdateAndTesselateContext *context);

typedef struct {
    unsigned int material;
    PAR_UpdateFunction update;
    unsigned short unit_size;
    char pad0A;
    unsigned char vertices_per_primitive;
    void (*destroy)(PAR_Group *group);
    PAR_Group head;
    unsigned short width;
    unsigned short height;
} PAR_System;

typedef struct {
    PAR_System systems[32];
    unsigned int count;
    unsigned short order[64];
} PAR_SystemList;

typedef struct {
    char pad000[0x3C];
    PAR_SystemList list;
    char pad5C0[4];
    int sort_depth;
    char pad5C8;
    unsigned char unsorted;
} PAR_State;

typedef struct {
    unsigned int material;
    short sort_depth;
    unsigned char vertices_per_primitive;
    unsigned char flags;
    short index;
    unsigned short count;
    void *vertices;
    char *packet;
} DrawMesh;

typedef struct DRAW_ExtMaterial DRAW_ExtMaterial;

extern unsigned int g_draw_applyView;
extern int g_draw_vertSize[];
extern int g_draw_vertAlign[];
extern PAR_State D_01F695A8;
extern int g_draw_vertTail[1];
extern int g_draw_vertSpace[1];
extern DrawMesh *g_draw_currentMesh[1];
extern unsigned int g_draw_currentMaterial[1];
extern int g_draw_currentSortDepth[1];
extern int g_draw_currentVertPerPrim[1];

extern void func_1E7A3E0(void);
extern void func_01E7A830(PAR_System *system, PAR_Group *group);
extern void *DRAW_GetRenderContext__FUib(unsigned int context, int second);
extern int DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi(
    void *vertices, int count, unsigned int material, int vertices_per_primitive,
    int sort_depth, const DRAW_ExtMaterial *extended, unsigned int context);

static __inline__ int VertexSize(int material)
{
    return g_draw_vertSize[material >> 2 & 0xF];
}

static __inline__ PAR_System *GetSystem(PAR_SystemList *list, int index)
{
    return &list->systems[index];
}

static __inline__ int OutOfRange(int value, int low, int high)
{
    int below = value < low;
    int above = value > high;

    return above | below;
}

static __inline__ int IsOverlay(int layer)
{
    return layer >= 20 && layer < 24;
}

static __inline__ int RoundUp(int value, int mask)
{
    return (value + mask) & ~mask;
}

static __inline__ void AlignStart(int alignment)
{
    int mask = alignment - 1;
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (g_draw_applyView & (1 << i)) {
            int old = g_draw_vertTail[i];
            int start = RoundUp(old, mask);

            g_draw_vertTail[i] = start;
            g_draw_vertSpace[i] -= start - old;
        }
    }
}

static __inline__ void AlignEnd(int alignment)
{
    int mask = alignment - 1;
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (g_draw_applyView & (1 << i))
            g_draw_vertSpace[i] = RoundUp(g_draw_vertTail[i] + g_draw_vertSpace[i] - mask, mask) - g_draw_vertTail[i];
    }
}

static __inline__ void AddMesh(int count, unsigned int material, int sort_depth, int vertices_per_primitive)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (g_draw_applyView & (1 << i)) {
            if (material == g_draw_currentMaterial[i] && sort_depth == g_draw_currentSortDepth[i]
                && vertices_per_primitive == g_draw_currentVertPerPrim[i])
                g_draw_currentMesh[i]->count += count;
            else if (!DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi((void *)g_draw_vertTail[i], count, material,
                         vertices_per_primitive, sort_depth, 0, i))
                return;
            g_draw_currentMaterial[i] = material;
            g_draw_currentSortDepth[i] = sort_depth;
            g_draw_currentVertPerPrim[i] = vertices_per_primitive;
            g_draw_vertTail[i] += count * VertexSize(material);
            g_draw_vertSpace[i] -= count * VertexSize(material);
        }
    }
}

void PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib(int first, int last, unsigned int context, int unused)
{
    PAR_UpdateAndTesselateContext contexts[2];
    int i;
    PAR_SystemList *list;
    unsigned short *order;
    unsigned short *end;

    g_draw_applyView = 1 << context;
    if (D_01F695A8.unsorted)
        func_1E7A3E0();
    for (i = 0; i < 2; i++)
        contexts[i].context = DRAW_GetRenderContext__FUib(context, i != 0);
    list = &D_01F695A8.list;
    order = list->order;
    end = order + list->count;
    for (; order != end; order++) {
        PAR_SystemList *systems = &D_01F695A8.list;
        PAR_System *system = GetSystem(systems, *order);
        PAR_Group *group = &system->head;
        unsigned int material;
        int layer;
        PAR_UpdateAndTesselateContext *target;
        PAR_UpdateFunction update;
        int vertices_per_primitive;
        int format;
        int alignment;
        int size;
        int vertices;
        PAR_Group *head;
        int capacity;
        int space;
        int count;
        int sort_depth;

        if (group->units_next == (PAR_Unit *)group && group->previous == group)
            continue;
        material = system->material;
        layer = material >> 27;
        if (OutOfRange(layer, first, last))
            continue;
        target = &contexts[IsOverlay(layer)];
        vertices_per_primitive = system->vertices_per_primitive;
        update = system->update;
        target->width = system->width;
        target->height = system->height;
        format = material >> 2 & 0xF;
        size = g_draw_vertSize[format];
        alignment = g_draw_vertAlign[format];
        AlignStart(alignment);
        AlignEnd(alignment);
        space = g_draw_vertSpace[context];
        capacity = space / size;
        count = 0;
        sort_depth = 0;
        vertices = g_draw_vertTail[context];
        head = group;
        do {
            PAR_Group *next = group->previous;

            if (group->units_next != (PAR_Unit *)group) {
                int added;
                int new_sort_depth;

                D_01F695A8.sort_depth = 0;
                added = update((void *)vertices, capacity, group, target);
                count += added;
                func_01E7A830(system, group);
                new_sort_depth = D_01F695A8.sort_depth;
                vertices += added * size;
                space = g_draw_vertSpace[context];
                capacity = space / size - count;
                if (sort_depth != new_sort_depth) {
                    if (count > 0) {
                        AddMesh(count, material, new_sort_depth, vertices_per_primitive);
                        count = 0;
                    }
                    sort_depth = new_sort_depth;
                }
            }
            group = next;
        } while (group != head);
        if (count > 0)
            AddMesh(count, material, sort_depth, vertices_per_primitive);
    }
}
