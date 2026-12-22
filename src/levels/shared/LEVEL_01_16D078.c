/* RAC5 role
 * Symbol: func_16D078
 * Name: CollectSlotTargets
 * Kind: descriptive
 * Subsystem: Object effects / Target slots
 * Confidence: high
 * Behavior: Goes through the twelve slots of an object. It copies the
 *   position of the node in each used slot to the next output record, calls
 *   the update function of the node unless bit 8 of the slot flags is set, and
 *   keeps the record when the node has none of the flags 2, 4 and 8. A kept
 *   record gets the slot, one of two radii chosen by bit 1 of the slot flags,
 *   the slot number and a cleared state. The output position of the selected
 *   slot is stored through the last argument, and the number of records is
 *   returned.
 * Evidence: The update function is at 0x1C of the class of the node. The
 *   caller LEVEL_01_16CCA0 gives a buffer of twelve 0x20-byte records and uses
 *   the result as a count for the effect functions that follow. That the two
 *   floats of a slot are radii is a guess from their place next to the
 *   position.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x16D078, LEVEL_02.REL + 0x1812B0,
 *   LEVEL_03.REL + 0x1684F0 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x16D078 */
typedef struct Node Node;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x1C];
    void (*update)(Node *node, float time);
} NodeClass;

struct Node {
    char pad_00[0x30];
    Vec4 position;
    NodeClass *class_info;
    char pad_44[0x20];
    unsigned int flags;
};

typedef struct {
    Node *node;
    char pad_04[0xC];
    float radius_a;
    float radius_b;
    unsigned char flags;
    unsigned char used;
} Slot;

typedef struct {
    Slot slots[12];
    char pad_150[9];
    unsigned char selected;
} Object;

typedef struct {
    Slot *slot;
    Vec4 position;
    float radius;
    int state;
    int index;
} Target;

static __inline__ void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

int func_16D078(Object *object, Target *targets, float time, unsigned char *selected)
{
    int count = 0;
    unsigned char i;

    for (i = 0; i < 12; i++) {
        Slot *slot = &object->slots[i];
        Node *node = slot->node;

        if (i == object->selected)
            *selected = count;
        if (node != 0) {
            Copy4(&targets[count].position, &node->position);
            if (!(slot->flags & 8))
                node->class_info->update(node, time);
            if (!(node->flags & 0xE)) {
                targets[count].slot = slot;
                targets[count].index = i;
                targets[count].state = 0;
                slot->used = 0;
                targets[count].radius = targets[count].slot->flags & 1 ? object->slots[i].radius_a : object->slots[i].radius_b;
                count++;
            }
        }
    }
    return count;
}
