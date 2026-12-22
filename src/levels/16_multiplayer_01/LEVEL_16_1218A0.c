/* RAC5 role
 * Symbol: func_1218A0
 * Name: ResetGameSetup
 * Kind: inferred
 * Subsystem: Multiplayer / Game setup
 * Confidence: medium
 * Behavior: Sets the eight words of the setup record D_001BC090 to their
 *   start values: the first four to 0, then 1, 10, 5 and 0xFFFF. It then
 *   passes the data of the current player slot, four bytes into its 0x5F8-byte
 *   record, to func_121B90.
 * Evidence: func_121B90 hands the same record to a function that prints one
 *   text or number for each word and copies them to the shared state. The slot
 *   number is the word at +0x174 of the object in D_001E00A8. The caller runs
 *   this once. The meaning of the single words is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1218A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1218A0 */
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

extern struct Record D_001BC090;
extern struct Context *D_001E00A8;
extern struct Player *D_001A1AB8;
extern void func_121B90(void *body);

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

void func_1218A0(void)
{
    Reset(&D_001BC090, 1, 10, 5);
    func_121B90((char *)D_001A1AB8 + (D_001E00A8->index * sizeof(struct Player) + 4));
}
