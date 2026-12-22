/* RAC5 role
 * Symbol: func_13C508
 * Name: DeactivateAgentOfDoom
 * Kind: descriptive
 * Subsystem: Enemies / Agent of Doom
 * Confidence: medium
 * Behavior: When the armed byte of the object's record is set, it releases
 *   each of the eight non-null pointers of the record and clears their slots.
 *   A pointer equal to the one in D_0020A698 only clears that global, any
 *   other one goes to func_099820. It then unlinks the record's list node if
 *   it has a back link, and sets the done byte to 1.
 * Evidence: The body is AgentOfDoom::deactivate in the class table.
 *   func_099820 is the PAR_UnitDestroy, and D_0020A698 is the particle being
 *   updated in LEVEL_01_0E4D50, so the eight slots hold particles. The meaning
 *   of the armed byte at 0xED and of the list that the node belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x13C508; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x13C508 */
typedef struct Node {
    struct Node *next;
    char pad_04[0x10];
    struct Node *back;
} Node;

typedef struct Rec {
    Node node;
    unsigned char done;
    char pad_19[0x38 - 0x19];
    int *slots[8];
    char pad_58[0xED - 0x58];
    unsigned char armed;
} Rec;

typedef struct Obj {
    char pad_00[0x58];
    Rec *rec;
} Obj;

struct ActiveParticle {
    int *record;
};

extern struct ActiveParticle D_0020A698;
extern void func_099820(int *p);

static __inline__ void Release(int **slot)
{
    if (*slot == D_0020A698.record) {
        D_0020A698.record = 0;
    } else {
        func_099820(*slot);
    }
    *slot = 0;
}

void func_13C508(Obj *o)
{
    Rec *r = o->rec;
    unsigned int i;

    if (r->armed != 0) {
        for (i = 0; i < 8; i++) {
            int **slots = r->slots;
            int **slot = &r->slots[i];

            if (*slot != 0) {
                Release(slot);
                slots[i] = 0;
            }
        }
    }
    if (r->node.back != 0) {
        r->node.back->next = r->node.next;
        if (r->node.next == 0) {
            r->node.back = 0;
        } else {
            r->node.next->back = r->node.back;
            r->node.back = 0;
        }
    }
    r->done = 1;
}
