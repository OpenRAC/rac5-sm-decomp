/* RAC5 role
 * Symbol: func_13BA48
 * Name: ReplaceAnimationInSlot
 * Kind: inferred
 * Subsystem: Animation / Lists
 * Confidence: medium
 * Behavior: Releases the object of a slot, asks the owner for a new one, puts
 *   it into the list of the owner, counts one more use of it and stores it in
 *   the slot, which is cleared when no object is left. The C returns nothing
 *   although it is declared with a result; retail leaves the new count of uses
 *   in the result register, or 0 without an object.
 * Evidence: func_13BAF0 hands the result on, and none of its callers reads it.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x13BA48; 2 complete USA placements share
 *   this behavior
 */

/* LEVEL_15:0x13BA48 -- releases the slot's current object, allocates a new one for the owner and links it into the owner's list, storing it in the slot (or clearing the slot when the allocation fails). */
typedef struct Link {
    struct Link *prev;
    struct Link *next;
} Link;

typedef struct X {
    char pad[0xC4];
    unsigned int refs;
    char p[12];
    Link node;
} X;

typedef struct Y {
    char p[12];
    Link **head;
} Y;

extern void func_13B338(X *);
extern X *func_13B390(Y *, float, float);

int func_13BA48(void *unused, X **slot, Y *owner, float a, float b)
{
    X *x;
    Link **head;

    if (*slot) {
        func_13B338(*slot);
    }
    head = owner->head;
    x = func_13B390(owner, a, b);
    if (x) {
        Link *n = &x->node;
        Link *p = *head;
        Link *next = p->next;

        n->prev = p;
        n->next = next;
        next->prev = n;
        p->next = n;
        x->refs++;
        *slot = x;
    } else {
        *slot = 0;
    }
}
