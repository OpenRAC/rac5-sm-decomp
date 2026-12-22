/* RAC5 role
 * Symbol: func_0708C8
 * Name: AssignOldestBuffer
 * Kind: descriptive
 * Subsystem: Animation / Joint buffers
 * Confidence: medium
 * Behavior: Does nothing for an inactive object. Otherwise it searches the
 *   buffer table for the entry that is at least as large as the model needs
 *   and has the oldest frame stamp, moves that buffer to the front of its list
 *   and stamps it with the current frame. It takes the buffer away from its
 *   former owner, links it with the object and calls func_06E360 to reset the
 *   records.
 * Evidence: func_06E360 calls this function when the object has no buffer
 *   and then clears one record of 0x70 bytes per joint in the buffer.
 *   D_00148C38 is read as the frame number in many functions. That the buffers
 *   hold joints is inferred from the neighbouring joint matrix functions.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0708C8, LEVEL_21.REL + 0x0708C8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0708C8 */
typedef struct Node Node;
typedef struct Object Object;
typedef struct Buffer Buffer;

struct Node {
    Node *next;
    Node *prev;
};

typedef struct {
    Node *first;
    Node *last;
} List;

struct Buffer {
    Node link;
    int unknown_08;
    Object *owner;
    List *list;
    unsigned int stamp;
};

typedef struct {
    unsigned int size;
    int unknown_04;
    Buffer *buffer;
} Entry;

typedef struct {
    int unknown_00;
    unsigned int size;
} Layout;

typedef struct {
    Layout *layout;
} Model;

struct Object {
    Model *model;
    int active;
    char pad_08[8];
    Buffer *buffer;
};

typedef struct {
    unsigned int frame;
} Clock;

extern unsigned int D_0014AEF8;
extern Entry *D_001870B8;
extern Clock D_00148C38;

extern void func_06E360(Object *object);

static __inline__ void Remove(Node *node)
{
    Node *next = node->next;
    Node *prev = node->prev;

    prev->next = next;
    next->prev = prev;
}

static __inline__ void InsertBefore(Node *node, Node *other)
{
    Node *prev = other->prev;

    node->next = other;
    node->prev = prev;
    prev->next = node;
    other->prev = node;
}

void func_0708C8(Object *object)
{
    unsigned int limit;
    unsigned int oldest;
    Buffer *found;
    unsigned int i;

    if (!object->active)
        return;
    limit = object->model->layout->size;
    oldest = 0xFFFFFFFF;
    found = 0;
    for (i = 0; i < D_0014AEF8; i++) {
        Entry *entry = &D_001870B8[i];

        if (entry->size >= limit && entry->buffer->stamp < oldest) {
            found = entry->buffer;
            oldest = found->stamp;
        }
    }
    Remove(found->list->last);
    InsertBefore(&found->link, found->list->first);
    found->stamp = D_00148C38.frame;
    if (found->owner != 0)
        found->owner->buffer = 0;
    found->owner = object;
    object->buffer = found;
    func_06E360(object);
}
