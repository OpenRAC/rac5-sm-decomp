/* RAC5 role
 * Symbol: func_1D9690
 * Name: StopParticleStreamSounds
 * Kind: descriptive
 * Subsystem: Effects / Particle stream
 * Confidence: high
 * Behavior: Goes through all blocks of a particle stream and stops the sound
 *   of every particle record with func_1D7DA8, passing the settings of the
 *   stream along.
 * Evidence: The blocks form a linked list with an array of records of 0x30
 *   bytes and its count. func_1D7DA8 stops the positional sound of one record.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1D9690; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1D9690 */
typedef struct Node {
    struct Node *next;
    char pad04[0xC - 4];
    char *items;
    int count;
} Node;

typedef struct {
    char pad00[8];
    Node *list;
    char pad0C[0x1C - 0xC];
    int arg;
} Obj;

extern void func_1D7DA8(char *, int);

void func_1D9690(Obj *o)
{
    Node *n;
    int arg;
    char *p;
    char *end;

    n = o->list;
    arg = o->arg;
    if (n != 0) {
        do {
            p = n->items;
            end = p + n->count * 0x30;
            do {
                func_1D7DA8(p, arg);
                p += 0x30;
            } while (p != end);
            n = n->next;
        } while (n != 0);
    }
}
