/* RAC5 role
 * Symbol: func_122208
 * Name: ResetGameSetup
 * Kind: inferred
 * Subsystem: Multiplayer / Game setup
 * Confidence: medium
 * Behavior: Sets the eight words of the setup record D_001BD208 to their
 *   start values: the first four to 0, then 1, 10, 5 and 0xFFFF. It then
 *   passes the data of the current player slot, four bytes into its 0x5F8-byte
 *   record, to func_1224F8.
 * Evidence: func_1224F8 hands the same record to a function that prints one
 *   text or number for each word and copies them to the shared state. The slot
 *   number is the word at +0x174 of the object in D_001E0228. The caller runs
 *   this once. The meaning of the single words is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x122208; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x122208 */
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

extern struct Record D_001BD208;
extern struct Context *D_001E0228;
extern struct Player *D_001A2C38;
extern void func_1224F8(void *body);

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

void func_122208(void)
{
    Reset(&D_001BD208, 1, 10, 5);
    func_1224F8((char *)D_001A2C38 + (D_001E0228->index * sizeof(struct Player) + 4));
}
