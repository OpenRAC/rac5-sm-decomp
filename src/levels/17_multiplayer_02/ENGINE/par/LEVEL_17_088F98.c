/* RAC5 role
 * Symbol: func_088F98
 * Name: DrawParticleNodes
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Draws all particle nodes whose layer number, the top five bits
 *   of the node key, lies between two limits, for one view. It sorts the node
 *   list first when needed, aligns the write position of every active channel
 *   to the vertex format, and calls the draw callback of the node for each of
 *   its groups. The vertices written are joined to the last mesh when key,
 *   texture and blend mode are equal, otherwise a new mesh is allocated, and
 *   the write position and free space are moved on. The last argument, 0 in
 *   the known callers, is not read.
 * Evidence: func_087DC0 sorts the same list by key, func_089F30 is the twin
 *   of the boot function DRAW_AllocNextMesh, func_08A8E8 returns the render
 *   context of a view and func_088370 packs the unit blocks of a group.
 *   D_001B8B28 and D_001B8B50 give vertex size and alignment by format. The
 *   purpose of the layers 20 to 23, which use the second context, is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x088F98; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x088F98 */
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

extern unsigned int D_00197A44;
extern int D_001B8B28[];
extern int D_001B8B50[];
extern ParticleState D_0023F9D0;
extern int D_00245450[2];
extern int D_00245458[2];
extern Mesh *D_00245460[2];
extern int D_00245470[2];
extern int D_00245478[2];
extern int D_00245480[2];

extern void func_087DC0(void);
extern int func_08A8E8(int view, int second);
extern void func_088370(PAR_Node *node, PAR_Group *group);
extern int func_089F30(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);

static __inline__ int VertexSize(int key)
{
    return D_001B8B28[key >> 2 & 0xF];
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

    for (i = 0; i < 2; i++) {
        if (D_00197A44 & (1 << i)) {
            int old = D_00245450[i];
            int start = RoundUp(old, mask);

            D_00245450[i] = start;
            D_00245458[i] -= start - old;
        }
    }
}

static __inline__ void AlignEnd(int alignment)
{
    int mask = alignment - 1;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_00197A44 & (1 << i))
            D_00245458[i] = RoundUp(D_00245450[i] + D_00245458[i] - mask, mask) - D_00245450[i];
    }
}

static __inline__ void AddMesh(int count, int key, int texture, int blend)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_00197A44 & (1 << i)) {
            if (key == D_00245470[i] && texture == D_00245478[i] && blend == D_00245480[i])
                D_00245460[i]->count += count;
            else if (!func_089F30(D_00245450[i], count, key, blend, texture, 0, i))
                return;
            D_00245470[i] = key;
            D_00245478[i] = texture;
            D_00245480[i] = blend;
            D_00245450[i] += count * VertexSize(key);
            D_00245458[i] -= count * VertexSize(key);
        }
    }
}

void func_088F98(int first, int last, int view, int unused)
{
    DrawTarget targets[2];
    int i;
    NodeList *list;
    unsigned short *order;
    unsigned short *end;

    D_00197A44 = 1 << view;
    if (D_0023F9D0.unsorted)
        func_087DC0();
    for (i = 0; i < 2; i++)
        targets[i].context = func_08A8E8(view, i != 0);
    list = &D_0023F9D0.list;
    order = list->order;
    end = order + list->count;
    for (; order != end; order++) {
        NodeList *nodes = &D_0023F9D0.list;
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
        size = D_001B8B28[format];
        alignment = D_001B8B50[format];
        AlignStart(alignment);
        AlignEnd(alignment);
        space = D_00245458[view];
        capacity = space / size;
        count = 0;
        texture = 0;
        data = D_00245450[view];
        head = group;
        do {
            PAR_Group *next = group->outer_previous;

            if (group->next != (PAR_Block *)group) {
                int added;
                int new_texture;

                D_0023F9D0.texture = 0;
                added = draw(data, capacity, group, target);
                count += added;
                func_088370(node, group);
                new_texture = D_0023F9D0.texture;
                data += added * size;
                space = D_00245458[view];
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
