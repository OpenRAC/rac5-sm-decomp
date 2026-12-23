/* RAC5 role
 * Symbol: func_1C06D8
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_003A1AA0, installs func_1C0950 as the frame callback of the
 *   object, gives the slot in D_00211C18 its value from D_002A122C when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_001FD5E4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_06ADF0 creates the parts, and func_1C0950 moves and draws the same
 *   ribbon in each frame. func_069BE8 copies the vectors D_002318A0 and
 *   D_00220DD8 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C06D8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1C06D8 */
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

extern char D_003A1AA0[];
extern Shared D_00211C18;
extern int D_002A122C;
extern void *D_001FD5E4[1];
extern char D_002318A0[];
extern char D_00220DD8[];
extern void func_06ADF0(char *a);
extern void func_1C0950(void *object);
extern void func_069BE8(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1C06D8(Obj *o)
{
    func_06ADF0(D_003A1AA0);
    o->block->callback = func_1C0950;
    if (D_00211C18.slot == -1)
        D_00211C18.slot = D_002A122C;
    o->rec->w0C = 0;
    func_069BE8(D_001FD5E4[0], D_002318A0, D_00220DD8, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}
