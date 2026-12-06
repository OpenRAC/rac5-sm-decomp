/* Return inactive voice-list elements to the free list and refresh the lists. */
typedef struct Node { struct Node *prev,*next; } Node;
typedef struct Element Element;
struct Element { int active; union { Node links; Element *free_next; } u; };
typedef struct Group { int tag; Node sentinel; int count; int capacity; } Group;
extern Group D_002F2FE0[48];
extern Element *D_002F36A0[1];
extern void func_12B4D0(void);
void func_12B1F8(void)
{
    int i;
    for (i=0; i<48; ++i) {
        Group *group=&D_002F2FE0[i];
        Node *sentinel=&group->sentinel;
        Node *node=sentinel->next;
        while (node != sentinel) {
            Element *element=(Element *)((unsigned char *)node - 4);
            if (element->active) node=node->next;
            else {
                Node *prev=node->prev, *next=node->next;
                next->prev=prev; prev->next=next;
                node=next;
                --group->count;
                {
                    Element **slot=&element->u.free_next;
                    *slot=D_002F36A0[0];
                }
                D_002F36A0[0]=element;
            }
        }
    }
    func_12B4D0();
}
