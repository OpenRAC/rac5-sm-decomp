/* RAC5 role
 * Symbol: func_1E8FA0
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_003EA7C8, installs func_1E9248 as the frame callback of the
 *   object, gives the slot in D_00252548 its value from D_002E70AC when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_0023D4A4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_071420 creates the parts, and func_1E9248 moves and draws the same
 *   ribbon in each frame. func_070600 copies the vectors D_00275350 and
 *   D_00261AD8 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1E8FA0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1E8FA0 */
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

extern char D_003EA7C8[];
extern Shared D_00252548;
extern int D_002E70AC;
extern void *D_0023D4A4[1];
extern char D_00275350[];
extern char D_00261AD8[];
extern void func_071420(char *a);
extern void func_1E9248(void *object);
extern void func_070600(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1E8FA0(Obj *o)
{
    func_071420(D_003EA7C8);
    o->block->callback = func_1E9248;
    if (D_00252548.slot == -1)
        D_00252548.slot = D_002E70AC;
    o->rec->w0C = 0;
    func_070600(D_0023D4A4[0], D_00275350, D_00261AD8, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}
