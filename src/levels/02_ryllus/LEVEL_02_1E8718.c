/* RAC5 role
 * Symbol: func_1E8718
 * Name: StopParticleStreamSounds
 * Kind: descriptive
 * Subsystem: Effects / Particle stream
 * Confidence: high
 * Behavior: Goes through all blocks of a particle stream and stops the sound
 *   of every particle record with func_1E6E30, passing the settings of the
 *   stream along.
 * Evidence: The blocks form a linked list with an array of records of 0x30
 *   bytes and its count. func_1E6E30 stops the positional sound of one record.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1E8718; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1E8718 */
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

extern void func_1E6E30(char *, int);

void func_1E8718(Obj *o)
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
                func_1E6E30(p, arg);
                p += 0x30;
            } while (p != end);
            n = n->next;
        } while (n != 0);
    }
}
