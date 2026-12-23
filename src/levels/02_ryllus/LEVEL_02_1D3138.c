/* RAC5 role
 * Symbol: func_1D3138
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_003B02B8, installs func_1D33E0 as the frame callback of the
 *   object, gives the slot in D_0021DE20 its value from D_002AF32C when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_002095A4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_071058 creates the parts, and func_1D33E0 moves and draws the same
 *   ribbon in each frame. func_06FE50 copies the vectors D_0023FE10 and
 *   D_0022CDD8 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D3138; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1D3138 */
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

extern char D_003B02B8[];
extern Shared D_0021DE20;
extern int D_002AF32C;
extern void *D_002095A4[1];
extern char D_0023FE10[];
extern char D_0022CDD8[];
extern void func_071058(char *a);
extern void func_1D33E0(void *object);
extern void func_06FE50(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1D3138(Obj *o)
{
    func_071058(D_003B02B8);
    o->block->callback = func_1D33E0;
    if (D_0021DE20.slot == -1)
        D_0021DE20.slot = D_002AF32C;
    o->rec->w0C = 0;
    func_06FE50(D_002095A4[0], D_0023FE10, D_0022CDD8, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}
