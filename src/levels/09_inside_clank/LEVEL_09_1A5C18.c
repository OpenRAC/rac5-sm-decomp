/* RAC5 role
 * Symbol: func_1A5C18
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_0037FBB8, installs func_1A5E90 as the frame callback of the
 *   object, gives the slot in D_001F2AC8 its value from D_0027F5AC when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_001DE3E4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_0687D8 creates the parts, and func_1A5E90 moves and draws the same
 *   ribbon in each frame. func_0679B8 copies the vectors D_00210250 and
 *   D_00201A58 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1A5C18; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1A5C18 */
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

extern char D_0037FBB8[];
extern Shared D_001F2AC8;
extern int D_0027F5AC;
extern void *D_001DE3E4[1];
extern char D_00210250[];
extern char D_00201A58[];
extern void func_0687D8(char *a);
extern void func_1A5E90(void *object);
extern void func_0679B8(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1A5C18(Obj *o)
{
    func_0687D8(D_0037FBB8);
    o->block->callback = func_1A5E90;
    if (D_001F2AC8.slot == -1)
        D_001F2AC8.slot = D_0027F5AC;
    o->rec->w0C = 0;
    func_0679B8(D_001DE3E4[0], D_00210250, D_00201A58, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}
