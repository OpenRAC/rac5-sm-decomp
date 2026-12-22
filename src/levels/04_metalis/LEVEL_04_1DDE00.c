/* RAC5 role
 * Symbol: func_1DDE00
 * Name: ResetLinkedObjects
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Requests a new state for the two objects linked to an object.
 *   Skips empty links and passes the current state of each object and the
 *   number 8 to func_163018.
 * Evidence: The links are the second and third entry of the table at 0x58.
 *   func_163018 changes the state of an object of the collision grid. The
 *   class of the objects is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1DDE00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1DDE00 */
struct Elem {
    char pad_00[0x45];
    unsigned char b_45;
};

struct Obj {
    char pad_00[0x58];
    struct Elem **p_58;
};

void func_163018(struct Elem *a0, int a1, int a2);

void func_1DDE00(struct Obj *a0)
{
    struct Elem **p;
    struct Elem *e;
    unsigned int n;

    n = 0;
    p = a0->p_58 + 1;
    do {
        e = *p++;
        if (e != 0) {
            func_163018(e, e->b_45, 8);
        }
        n++;
    } while (n < 2);
}
