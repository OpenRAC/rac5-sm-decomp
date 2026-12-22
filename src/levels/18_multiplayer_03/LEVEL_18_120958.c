/* RAC5 role
 * Symbol: func_120958
 * Name: ResetGameSetup
 * Kind: inferred
 * Subsystem: Multiplayer / Game setup
 * Confidence: medium
 * Behavior: Sets the eight words of the setup record D_001BD510 to their
 *   start values: the first four to 0, then 1, 10, 5 and 0xFFFF. It then
 *   passes the data of the current player slot, four bytes into its 0x5F8-byte
 *   record, to func_120C48.
 * Evidence: func_120C48 hands the same record to a function that prints one
 *   text or number for each word and copies them to the shared state. The slot
 *   number is the word at +0x174 of the object in D_001E0428. The caller runs
 *   this once. The meaning of the single words is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x120958; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x120958 */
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

extern struct Record D_001BD510;
extern struct Context *D_001E0428;
extern struct Player *D_001A2F38;
extern void func_120C48(void *body);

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

void func_120958(void)
{
    Reset(&D_001BD510, 1, 10, 5);
    func_120C48((char *)D_001A2F38 + (D_001E0428->index * sizeof(struct Player) + 4));
}
