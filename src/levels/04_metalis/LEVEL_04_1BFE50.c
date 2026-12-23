/* RAC5 role
 * Symbol: func_1BFE50
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_003B3680, installs func_1C00C8 as the frame callback of the
 *   object, gives the slot in D_002224C0 its value from D_002B262C when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_0020DAA4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_06D7B8 creates the parts, and func_1C00C8 moves and draws the same
 *   ribbon in each frame. func_06C820 copies the vectors D_00240C88 and
 *   D_002317D8 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1BFE50; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1BFE50 */
typedef struct {
    char pad00[0xDC];
    void *callback;
} Block;

typedef struct {
    char pad00[0xC];
    int w0C;
} Rec;

typedef struct {
    char pad00[0x48];
    Block *block;
    char pad4C[0xC];
    Rec *rec;
} Obj;

typedef struct {
    char pad00[0xC];
    int slot;
} Shared;

extern char D_003B3680[];
extern Shared D_002224C0;
extern int D_002B262C;
extern void *D_0020DAA4[1];
extern char D_00240C88[];
extern char D_002317D8[];
extern void func_06D7B8(char *a);
extern void func_1C00C8(void *object);
extern void func_06C820(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1BFE50(Obj *o)
{
    func_06D7B8(D_003B3680);
    o->block->callback = func_1C00C8;
    if (D_002224C0.slot == -1)
        D_002224C0.slot = D_002B262C;
    o->rec->w0C = 0;
    func_06C820(D_0020DAA4[0], D_00240C88, D_002317D8, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}
