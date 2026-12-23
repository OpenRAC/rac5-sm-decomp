/* RAC5 role
 * Symbol: PAR_Emit__FPiP9PAR_Groupi
 * Name: PAR_Emit
 * Kind: recovered
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Asks for room for a number of particles in one particle group.
 *   Stores the granted number through the first pointer and returns the
 *   address of the first new particle, or null. A group that has got its first
 *   block is entered in the group list of its system.
 * Evidence: The boot symbol table names this address. func_01E7AC78 does the
 *   work for the 40-byte record of the system. The list head lies at offset
 *   0x10 of that record.
 * Scope: SCUS_976.15, BOOT 0x01E7B068, one placement
 */

/* USA boot 0x01E7B068, 148 bytes. */
typedef struct Node {
    struct Node *w0;
    struct Node *w4;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    unsigned char pad[0x10];
    unsigned short index;
} tGroup;

typedef struct { char b[0x28]; } tPAR_BLOCK;

extern tPAR_BLOCK par_blocks[];
extern void *func_01E7AC78(void *a, void *group, void *block, int count);

void *PAR_Emit__FPiP9PAR_Groupi(int *a, Node *group, int count) {
    tPAR_BLOCK *block = &par_blocks[((tGroup *)group)->index];
    void *result = func_01E7AC78(a, group, block, count);
    Node *head;
    Node *first;

    if (group->w4 != group) {
        first = group->next;
        if (first == group) {
            head = (Node *)((char *)block + 0x10);
            if (first != head) {
                first->prev = head;
                first->next = head->next;
                head->next->prev = first;
                head->next = first;
            }
        }
    }
    return result;
}
