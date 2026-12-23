/* RAC5 role
 * Symbol: func_09E0B8
 * Name: DrawParticleNodes
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Draws all particle nodes whose layer number, the top five bits
 *   of the node key, lies between two limits, for one view. It sorts the node
 *   list first when needed, aligns the write position to the vertex format and
 *   calls the draw callback of the node for each of its groups. The vertices
 *   written are joined to the last mesh when key, texture and blend mode are
 *   equal, otherwise a new mesh is allocated, and the write position and free
 *   space are moved on. The last argument, 0 in the known callers, is not
 *   read.
 * Evidence: func_09CE68 sorts the same list by key, func_09F040 is the twin
 *   of the boot function DRAW_AllocNextMesh, func_09F9F8 returns the render
 *   context of a view and func_09D490 packs the unit blocks of a group.
 *   D_002258F8 and D_00225920 give vertex size and alignment by format. This
 *   module has one draw channel where the multiplayer modules have two; the
 *   purpose of the layers 20 to 23, which use the second context, is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x09E0B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x09E0B8 */
typedef struct PAR_Block PAR_Block;
typedef struct PAR_Group PAR_Group;
typedef struct PAR_Node PAR_Node;

struct PAR_Group {
    PAR_Block *prev;
    PAR_Block *next;
    PAR_Group *outer_next;
    PAR_Group *outer_previous;
    char pad10[4];
};

typedef struct {
    int context;
    unsigned short width;
    unsigned short height;
} DrawTarget;

struct PAR_Node {
    unsigned int key;
    int (*draw)(int data, int capacity, PAR_Group *group, DrawTarget *target);
    unsigned short stride;
    char pad0A;
    unsigned char blend;
    char pad0C[4];
    PAR_Group head;
    unsigned short width;
    unsigned short height;
};

typedef struct {
    PAR_Node nodes[256];
    unsigned int count;
    unsigned short order[512];
} NodeList;

typedef struct {
    char pad0000[0x3C];
    NodeList list;
    char pad2C40[4];
    int texture;
    char pad2C48;
    unsigned char unsorted;
} ParticleState;

typedef struct {
    int key;
    short texture;
    unsigned char blend;
    unsigned char flags;
    short index;
    unsigned short count;
    int data;
    char *packet;
} Mesh;

extern unsigned int D_0020B434;
extern int D_002258F8[];
extern int D_00225920[];
extern ParticleState D_002AF790;
extern int D_002B3B08[1];
extern int D_002B3B10[1];
extern Mesh *D_002B3B18[1];
extern int D_002B3B28[1];
extern int D_002B3B30[1];
extern int D_002B3B38[1];

extern void func_09CE68(void);
extern int func_09F9F8(int view, int second);
extern void func_09D490(PAR_Node *node, PAR_Group *group);
extern int func_09F040(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);

static __inline__ int VertexSize(int key)
{
    return D_002258F8[key >> 2 & 0xF];
}

static __inline__ PAR_Node *GetNode(NodeList *list, int index)
{
    return &list->nodes[index];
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
        if (D_0020B434 & (1 << i)) {
            int old = D_002B3B08[i];
            int start = RoundUp(old, mask);

            D_002B3B08[i] = start;
            D_002B3B10[i] -= start - old;
        }
    }
}

static __inline__ void AlignEnd(int alignment)
{
    int mask = alignment - 1;
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_0020B434 & (1 << i))
            D_002B3B10[i] = RoundUp(D_002B3B08[i] + D_002B3B10[i] - mask, mask) - D_002B3B08[i];
    }
}

static __inline__ void AddMesh(int count, int key, int texture, int blend)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_0020B434 & (1 << i)) {
            if (key == D_002B3B28[i] && texture == D_002B3B30[i] && blend == D_002B3B38[i])
                D_002B3B18[i]->count += count;
            else if (!func_09F040(D_002B3B08[i], count, key, blend, texture, 0, i))
                return;
            D_002B3B28[i] = key;
            D_002B3B30[i] = texture;
            D_002B3B38[i] = blend;
            D_002B3B08[i] += count * VertexSize(key);
            D_002B3B10[i] -= count * VertexSize(key);
        }
    }
}

void func_09E0B8(int first, int last, int view, int unused)
{
    DrawTarget targets[2];
    int i;
    NodeList *list;
    unsigned short *order;
    unsigned short *end;

    D_0020B434 = 1 << view;
    if (D_002AF790.unsorted)
        func_09CE68();
    for (i = 0; i < 2; i++)
        targets[i].context = func_09F9F8(view, i != 0);
    list = &D_002AF790.list;
    order = list->order;
    end = order + list->count;
    for (; order != end; order++) {
        NodeList *nodes = &D_002AF790.list;
        PAR_Node *node = GetNode(nodes, *order);
        PAR_Group *group = &node->head;
        unsigned int key;
        int layer;
        DrawTarget *target;
        int (*draw)(int data, int capacity, PAR_Group *group, DrawTarget *target);
        int blend;
        int format;
        int alignment;
        int size;
        int data;
        PAR_Group *head;
        int capacity;
        int space;
        int count;
        int texture;

        if (group->next == (PAR_Block *)group && group->outer_previous == group)
            continue;
        key = node->key;
        layer = key >> 27;
        if (OutOfRange(layer, first, last))
            continue;
        target = &targets[IsOverlay(layer)];
        blend = node->blend;
        draw = node->draw;
        target->width = node->width;
        target->height = node->height;
        format = key >> 2 & 0xF;
        size = D_002258F8[format];
        alignment = D_00225920[format];
        AlignStart(alignment);
        AlignEnd(alignment);
        space = D_002B3B10[view];
        capacity = space / size;
        count = 0;
        texture = 0;
        data = D_002B3B08[view];
        head = group;
        do {
            PAR_Group *next = group->outer_previous;

            if (group->next != (PAR_Block *)group) {
                int added;
                int new_texture;

                D_002AF790.texture = 0;
                added = draw(data, capacity, group, target);
                count += added;
                func_09D490(node, group);
                new_texture = D_002AF790.texture;
                data += added * size;
                space = D_002B3B10[view];
                capacity = space / size - count;
                if (texture != new_texture) {
                    if (count > 0) {
                        AddMesh(count, key, new_texture, blend);
                        count = 0;
                    }
                    texture = new_texture;
                }
            }
            group = next;
        } while (group != head);
        if (count > 0)
            AddMesh(count, key, texture, blend);
    }
}
