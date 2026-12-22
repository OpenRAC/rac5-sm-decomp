/* RAC5 role
 * Symbol: func_1212C8
 * Name: ResetGameSetup
 * Kind: inferred
 * Subsystem: Multiplayer / Game setup
 * Confidence: medium
 * Behavior: Sets the eight words of the setup record D_001AF688 to their
 *   start values: the first four to 0, then 1, 10, 5 and 0xFFFF. It then
 *   passes the data of the current player slot, four bytes into its 0x5F8-byte
 *   record, to func_1215B8.
 * Evidence: func_1215B8 hands the same record to a function that prints one
 *   text or number for each word and copies them to the shared state. The slot
 *   number is the word at +0x174 of the object in D_001D13A8. The caller runs
 *   this once. The meaning of the single words is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1212C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1212C8 */
struct Record {
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
};

struct Player {
    char pad_00[4];
    char body[0x5F4];
};

struct Context {
    char pad_00[0x174];
    unsigned int index;
};

extern struct Record D_001AF688;
extern struct Context *D_001D13A8;
extern struct Player *D_001950B8;
extern void func_1215B8(void *body);

static __inline__ void Reset(struct Record *r, int e, int f, int g)
{
    r->e = e;
    r->f = f;
    r->g = g;
    r->a = 0;
    r->b = 0;
    r->c = 0;
    r->d = 0;
    r->h = 0xFFFF;
}

void func_1212C8(void)
{
    Reset(&D_001AF688, 1, 10, 5);
    func_1215B8((char *)D_001950B8 + (D_001D13A8->index * sizeof(struct Player) + 4));
}
