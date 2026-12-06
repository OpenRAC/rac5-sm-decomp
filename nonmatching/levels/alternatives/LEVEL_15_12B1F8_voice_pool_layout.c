/* USA LEVEL_15 and LEVEL_21 at 0x12B1F8.
 * Pinned GNU EE tools, -fno-rerun-loop-opt: 168 linked bytes at each placement.
 * The count decrement now precedes the free-head load. Five differing words
 * remain from +0x34, where the compiler materializes the entire pool address.
 * Reopen with a verified separate relocation for the free-head member.
 */

typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;
typedef struct Element Element;
struct Element {
    int active;
    union {
        Node links;
        Element *free_next;
    } u;
};
typedef struct Group {
    int tag;
    Node sentinel;
    int count;
    int capacity;
} Group;
typedef struct {
    Group groups[48];
    Element pool[64];
    Element *free_head;
} VoiceLists;
extern VoiceLists D_002F2FE0;
extern void func_12B4D0(void);
void func_12B1F8(void)
{
    int i;
    for (i = 0; i < 48; ++i) {
        Group *group = &D_002F2FE0.groups[i];
        Node *sentinel = &group->sentinel;
        Node *node = sentinel->next;
        while (node != sentinel) {
            Element *element = (Element *)((unsigned char *)node - 4);
            if (element->active) {
                node = node->next;
            } else {
                Node *prev = node->prev;
                Node *next = node->next;
                next->prev = prev;
                prev->next = next;
                node = next;
                --group->count;
                {
                    Element **slot = &element->u.free_next;
                    *slot = D_002F2FE0.free_head;
                }
                D_002F2FE0.free_head = element;
            }
        }
    }
    func_12B4D0();
}
