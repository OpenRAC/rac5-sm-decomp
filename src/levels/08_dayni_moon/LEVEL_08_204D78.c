/* RAC5 role
 * Symbol: func_204D78
 * Name: ResetLinkedObjects
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Requests a new state for the two objects linked to an object.
 *   Skips empty links and passes the current state of each object and the
 *   number 8 to func_168D58.
 * Evidence: The links are the second and third entry of the table at 0x58.
 *   func_168D58 changes the state of an object of the collision grid. The
 *   class of the objects is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x204D78; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x204D78 */
struct Elem {
    char pad_00[0x45];
    unsigned char b_45;
};

struct Obj {
    char pad_00[0x58];
    struct Elem **p_58;
};

void func_168D58(struct Elem *a0, int a1, int a2);

void func_204D78(struct Obj *a0)
{
    struct Elem **p;
    struct Elem *e;
    unsigned int n;

    n = 0;
    p = a0->p_58 + 1;
    do {
        e = *p++;
        if (e != 0) {
            func_168D58(e, e->b_45, 8);
        }
        n++;
    } while (n < 2);
}
