/* RAC5 role
 * Symbol: func_196348
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_003663C8, installs func_1965C0 as the frame callback of the
 *   object, gives the slot in D_001DC1D0 its value from D_0026926C when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_001C79E4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_065380 creates the parts, and func_1965C0 moves and draws the same
 *   ribbon in each frame. func_064570 copies the vectors D_001F6720 and
 *   D_001EAFD8 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x196348; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x196348 */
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

extern char D_003663C8[];
extern Shared D_001DC1D0;
extern int D_0026926C;
extern void *D_001C79E4[1];
extern char D_001F6720[];
extern char D_001EAFD8[];
extern void func_065380(char *a);
extern void func_1965C0(void *object);
extern void func_064570(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_196348(Obj *o)
{
    func_065380(D_003663C8);
    o->block->callback = func_1965C0;
    if (D_001DC1D0.slot == -1)
        D_001DC1D0.slot = D_0026926C;
    o->rec->w0C = 0;
    func_064570(D_001C79E4[0], D_001F6720, D_001EAFD8, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}
