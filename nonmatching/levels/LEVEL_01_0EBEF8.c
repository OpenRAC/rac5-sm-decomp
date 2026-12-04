/* Trims the 36-byte particle ring against the hit and applies the displacement to the remaining records.
 *
 * All 17 isolated SN links are exact with reviewed packed call sites.
 * The shared source still needs accepted controls for both local calls.
 * Review paired accepted call controls for the trim and displacement helpers before integration.
 */
typedef struct Node {
    struct Node *prev;
    struct Node *next;
    char *data;
    unsigned short first;
    unsigned short count;
} Node;

typedef struct {
    Node nodes;
    unsigned char reserved_10[8];
    float displacement;
} Effect;

extern int func_0EBDB0(void **output, Node *head, int stride, int float_offset);
extern void func_0EBEA0(Node *node, char *first, float delta, Node *stop,
                        int stride, int float_offset);

void func_0EBEF8(Effect *effect)
{
    void *hit[2];
    Node *head = &effect->nodes;
    Node *node = head->next;

    func_0EBDB0(hit, head, 36, 0);
    for (; node != head; node = node->next) {
        func_0EBEA0(node, node->data + node->first * 36,
                    -effect->displacement, head, 36, 0);
    }
}
