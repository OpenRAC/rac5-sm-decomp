/* RAC5 role
 * Symbol: func_0170D0
 * Name: BackupWorldInstances
 * Kind: descriptive
 * Subsystem: World / Saved state
 * Confidence: high
 * Behavior: Allocates one memory block and copies the present state of all
 *   level instances into it, so that the level can later be put back. For
 *   every moby it stores the transform, two words, one byte and a copy of its
 *   variables; for the instances of the two scenery tables it stores the
 *   transform and one or two extra values. Two empty bit tables, one bit per
 *   moby, complete the block. The block is kept in the global D_001C27CC and
 *   the function returns 1, or 0 when there is no memory.
 * Evidence: func_101FC8 is the accepted memory allocation, called with file
 *   name and line 1520. The copies are 64-byte matrices followed by single
 *   fields, and LEVEL_01:018848 copies the same record layout from the block
 *   back into the tables. LEVEL_01:019478 tests one bit of the bit tables.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0170D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0170D0 */
typedef struct {
    float m[16];
} Matrix;

typedef struct {
    Matrix transform;
    char pad40[5];
    unsigned char mode;
    char pad46[0xE];
    void *vars;
    char pad58[4];
    int f5C;
    char pad60[4];
    int flags;
    char pad68[0x18];
} Moby;

typedef struct {
    char pad00[0xC];
    Moby *mobys;
    char pad10[0x1C];
    unsigned int varSize;
    unsigned int count;
    char pad34[0x10];
} MobyClass;

typedef struct {
    Matrix transform;
    char pad40[0x1C];
    int f5C;
    char pad60;
    unsigned char f61;
    unsigned char links;
} Tie;

typedef struct {
    Matrix transform;
    char pad40[0x11];
    unsigned char links;
    char pad52;
    unsigned char f53;
} Shrub;

typedef struct {
    char pad00[0x1C];
    Shrub *shrubs;
    unsigned int shrubCount;
    char pad24[8];
    char *ties;
    unsigned int tieCount;
    MobyClass *classes;
    unsigned int classCount;
    char pad3C[0xC];
    unsigned int mobyCount;
} World;

typedef struct {
    World *active;
} WorldSlot;

typedef struct {
    Matrix transform;
    void *vars;
    int f44;
    int flags;
    unsigned char mode;
} SavedMoby;

typedef struct {
    Matrix transform;
    int f40;
    unsigned char f44;
} SavedTie;

typedef struct {
    Matrix transform;
    unsigned char f40;
} SavedShrub;

typedef struct {
    SavedMoby *mobys;
    SavedTie *ties;
    SavedShrub *shrubs;
    unsigned char *bitsA;
    unsigned char *bitsB;
    int pad14[3];
} Backup;

typedef struct {
    Backup *active;
} BackupSlot;

extern WorldSlot D_001DA190;
extern BackupSlot D_001C27CC;
extern char D_001DEF98[];

extern void *func_101FC8(unsigned int size, int type, char *file, unsigned int line);
extern void *memcpy(void *out, const void *in, unsigned int size);
extern void *memset(void *out, int value, unsigned int size);

#define ALIGN(x, n) (((x) + (n) - 1) & ~((n) - 1u))

int func_0170D0(void)
{
    MobyClass *mobyClass;
    MobyClass *classEnd;
    unsigned int vars;
    unsigned int end;
    unsigned int ties;
    unsigned int shrubs;
    unsigned int bitsA;
    unsigned int bitsB;
    unsigned int bytes;
    char *block;

    vars = sizeof(Backup) + D_001DA190.active->mobyCount * sizeof(SavedMoby);
    mobyClass = D_001DA190.active->classes;
    classEnd = mobyClass + D_001DA190.active->classCount;
    end = vars;
    for (; mobyClass < classEnd; mobyClass++)
        end += ALIGN(mobyClass->count * mobyClass->varSize, 16);
    ties = end;
    shrubs = ties + ALIGN(D_001DA190.active->tieCount * sizeof(SavedTie), 16);
    bitsA = shrubs + ALIGN(D_001DA190.active->shrubCount * sizeof(SavedShrub), 16);
    bytes = ALIGN(D_001DA190.active->mobyCount, 32) / 8;
    bitsB = bitsA + ALIGN(bytes, 16);
    end = bitsB + ALIGN(bytes, 16);
    block = func_101FC8(end, 15, D_001DEF98, 1520);
    if (block == 0)
        return 0;
    D_001C27CC.active = (Backup *)block;
    D_001C27CC.active->mobys = (SavedMoby *)(block + sizeof(Backup));
    D_001C27CC.active->ties = (SavedTie *)(block + ties);
    D_001C27CC.active->shrubs = (SavedShrub *)(block + shrubs);
    D_001C27CC.active->bitsA = (unsigned char *)(block + bitsA);
    D_001C27CC.active->bitsB = (unsigned char *)(block + bitsB);
    {
        SavedMoby *saved = D_001C27CC.active->mobys;

        mobyClass = D_001DA190.active->classes;
        classEnd = mobyClass + D_001DA190.active->classCount;
        for (; mobyClass < classEnd; mobyClass++) {
            Moby *moby = mobyClass->mobys;
            Moby *mobyEnd = moby + mobyClass->count;

            for (; moby < mobyEnd; moby++, saved++) {
                saved->transform = moby->transform;
                saved->f44 = moby->f5C;
                saved->flags = moby->flags;
                saved->mode = moby->mode;
                if (moby->vars != 0) {
                    saved->vars = block + vars;
                    memcpy(saved->vars, moby->vars, mobyClass->varSize);
                    vars += mobyClass->varSize;
                } else {
                    saved->vars = 0;
                }
            }
            vars = ALIGN(vars, 16);
        }
    }
    {
        char *tie = D_001DA190.active->ties;
        SavedTie *saved = D_001C27CC.active->ties;
        SavedTie *savedEnd = saved + D_001DA190.active->tieCount;

        for (; saved < savedEnd; saved++) {
            saved->transform = ((Tie *)tie)->transform;
            saved->f40 = ((Tie *)tie)->f5C;
            saved->f44 = ((Tie *)tie)->f61;
            tie += 0x64 + ((Tie *)tie)->links * 8;
        }
    }
    {
        char *shrub = (char *)D_001DA190.active->shrubs;
        SavedShrub *saved = D_001C27CC.active->shrubs;
        SavedShrub *savedEnd = saved + D_001DA190.active->shrubCount;

        for (; saved < savedEnd; saved++) {
            saved->transform = ((Shrub *)shrub)->transform;
            saved->f40 = ((Shrub *)shrub)->f53;
            shrub += 0x54 + ((Shrub *)shrub)->links * 8;
        }
    }
    memset(D_001C27CC.active->bitsA, 0, bytes);
    memset(D_001C27CC.active->bitsB, 0, bytes);
    return 1;
}
