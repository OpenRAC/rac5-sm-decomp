/* RAC5 role
 * Symbol: func_1CA668
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_003ADDA0, installs func_1CA910 as the frame callback of the
 *   object, gives the slot in D_0021DA70 its value from D_002AD72C when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_002088E4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_06CA58 creates the parts, and func_1CA910 moves and draws the same
 *   ribbon in each frame. func_06BAC0 copies the vectors D_0023E0B0 and
 *   D_0022CB58 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1CA668; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1CA668 */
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

extern char D_003ADDA0[];
extern Shared D_0021DA70;
extern int D_002AD72C;
extern void *D_002088E4[1];
extern char D_0023E0B0[];
extern char D_0022CB58[];
extern void func_06CA58(char *a);
extern void func_1CA910(void *object);
extern void func_06BAC0(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1CA668(Obj *o)
{
    func_06CA58(D_003ADDA0);
    o->block->callback = func_1CA910;
    if (D_0021DA70.slot == -1)
        D_0021DA70.slot = D_002AD72C;
    o->rec->w0C = 0;
    func_06BAC0(D_002088E4[0], D_0023E0B0, D_0022CB58, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}
