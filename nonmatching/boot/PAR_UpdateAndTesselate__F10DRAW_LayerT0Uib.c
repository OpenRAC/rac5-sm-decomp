/* SCUS_976.15 boot, 0x01E7B188..0x01E7B754. The following word is alignment.
 * Isolated pinned GNU compile and SN link at -O2 -G0 emit 1216 of 1484 bytes.
 * The first difference is at +0x00, where the frame is 192 instead of 240 bytes.
 * Retail keeps wide caller-save slots across both mesh registration paths.
 * Reopen when the callback and allocator live ranges across those paths can be
 * expressed with the measured temporary widths.
 */
typedef struct PAR_Group {
    struct PAR_Group *link00;
    struct PAR_Group *link04;
    struct PAR_Group *link08;
    struct PAR_Group *link0C;
} PAR_Group;

typedef struct PAR_UpdateAndTesselateContext {
    void *drawContext;
    unsigned short field04;
    unsigned short field06;
} PAR_UpdateAndTesselateContext;

typedef int (*ParticleUpdate)(void *destination, int capacity, const PAR_Group *group,
                              const PAR_UpdateAndTesselateContext *context);

typedef struct {
    unsigned int material;
    ParticleUpdate update;
    unsigned short field08;
    unsigned char field0A;
    unsigned char verticesPerPrimitive;
    void (*destroy)(PAR_Group *group);
    PAR_Group groups;
    unsigned char field20[4];
    unsigned short field24;
    unsigned short field26;
} ParticleSystem;

typedef struct {
    ParticleSystem systems[32];
    unsigned int count;
    unsigned short order[32];
} ParticleSystems;

typedef struct {
    unsigned char field00[10];
    unsigned short vertexCount;
    unsigned char field0C[8];
} ParticleDrawMesh;

typedef struct DRAW_ExtMaterial DRAW_ExtMaterial;
typedef char ParticleSystemStride[sizeof(ParticleSystem) == 40 ? 1 : -1];
typedef char ParticleContextStride[sizeof(PAR_UpdateAndTesselateContext) == 8 ? 1 : -1];
typedef char ParticleDrawMeshStride[sizeof(ParticleDrawMesh) == 20 ? 1 : -1];

extern ParticleSystems D_01F695E4;
extern int D_01F69B6C;
extern unsigned char D_01F69B71;
extern const int g_draw_vertSize[];
extern const unsigned int g_draw_vertAlign[];
extern unsigned int g_draw_applyView;
extern unsigned char *g_draw_vertTail[];
extern int g_draw_vertSpace[];
extern ParticleDrawMesh *g_draw_currentMesh[];
extern unsigned int g_draw_currentMaterial[];
extern int g_draw_currentSortDepth[];
extern int g_draw_currentVertPerPrim[];

extern void func_1E7A3E0(void);
extern void func_1E7A830(ParticleSystem *system, PAR_Group *group);
extern void *DRAW_GetRenderContext__FUib(unsigned int context, int alternate);
extern int DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi(
    void *vertices, int count, unsigned int material, int verticesPerPrimitive,
    int sortDepth, const DRAW_ExtMaterial *extended, unsigned int context);

static __inline__ int addDrawMesh(unsigned int material, int sortDepth, int verticesPerPrimitive,
                                  int count, int stride)
{
    unsigned char *tail;
    int bytes;

    /* This boot path registers one view. The callback uses the requested view. */
    if ((g_draw_applyView & 1u) == 0)
        return 1;

    tail = g_draw_vertTail[0];
    if (g_draw_currentMaterial[0] == material && g_draw_currentSortDepth[0] == sortDepth &&
        g_draw_currentVertPerPrim[0] == verticesPerPrimitive) {
        g_draw_currentMesh[0]->vertexCount += count;
    } else if (DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi(tail, count, material,
                   verticesPerPrimitive, sortDepth, 0, 0) == 0) {
        return 0;
    }

    bytes = count * stride;
    g_draw_currentMaterial[0] = material;
    g_draw_currentSortDepth[0] = sortDepth;
    g_draw_currentVertPerPrim[0] = verticesPerPrimitive;
    g_draw_vertTail[0] += bytes;
    g_draw_vertSpace[0] -= bytes;
    return 1;
}

void PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib(int first, int last, unsigned int context,
                                               unsigned char option)
{
    PAR_UpdateAndTesselateContext draw[2];
    unsigned short *index, *end;
    unsigned int i;

    g_draw_applyView = 1u << (context & 31u);
    if (D_01F69B71)
        func_1E7A3E0();
    for (i = 0; i < 2; i++)
        draw[i].drawContext = DRAW_GetRenderContext__FUib(context, i != 0);

    index = D_01F695E4.order;
    end = index + D_01F695E4.count;
    while (index != end) {
        ParticleSystem *system = &D_01F695E4.systems[*index++];
        PAR_Group *head = &system->groups;
        unsigned int material;
        unsigned int format;
        unsigned int alignment;
        PAR_UpdateAndTesselateContext *parameters;
        unsigned char *tail;
        int stride, layer, verticesPerPrimitive, pending, available, lastDepth;
        ParticleUpdate update;
        PAR_Group *group;

        if (head->link04 == head && head->link0C == head)
            continue;
        material = system->material;
        layer = material >> 27;
        if (layer < first || layer > last)
            continue;

        format = (material >> 2) & 15u;
        alignment = g_draw_vertAlign[format];
        stride = g_draw_vertSize[format];
        parameters = &draw[(unsigned int)layer - 20u < 4u];
        parameters->field04 = system->field24;
        parameters->field06 = system->field26;
        update = system->update;
        verticesPerPrimitive = system->verticesPerPrimitive;

        if (g_draw_applyView & 1u) {
            unsigned int address = (unsigned int)g_draw_vertTail[0];
            unsigned int aligned = (address + alignment - 1u) & -alignment;

            g_draw_vertTail[0] = (unsigned char *)aligned;
            g_draw_vertSpace[0] -= aligned - address;
        }
        if (g_draw_applyView & 1u) {
            unsigned int address = (unsigned int)g_draw_vertTail[0];

            g_draw_vertSpace[0] = ((address + g_draw_vertSpace[0]) & -alignment) - address;
        }

        tail = g_draw_vertTail[context];
        available = g_draw_vertSpace[context] / stride;
        pending = 0;
        lastDepth = 0;
        for (group = head->link0C; group != head;) {
            PAR_Group *next = group->link0C;

            if (group->link04 != head) {
                int count, depth;

                D_01F69B6C = 0;
                count = update(tail, available, group, parameters);
                pending += count;
                func_1E7A830(system, group);
                tail += count * stride;
                depth = D_01F69B6C;
                available = g_draw_vertSpace[context] / stride - pending;
                if (depth != lastDepth) {
                    if (pending > 0 && !addDrawMesh(material, depth, verticesPerPrimitive, pending, stride))
                        pending = 0;
                    lastDepth = depth;
                }
            }
            group = next;
        }
        if (pending > 0)
            addDrawMesh(material, lastDepth, verticesPerPrimitive, pending, stride);
    }
}
