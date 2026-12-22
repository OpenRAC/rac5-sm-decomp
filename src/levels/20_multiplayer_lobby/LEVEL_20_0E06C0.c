/* RAC5 role
 * Symbol: func_0E06C0
 * Name: ResolveModelTextures
 * Kind: descriptive
 * Subsystem: Files / Model setup
 * Confidence: medium
 * Behavior: Prepares the model part of a loaded file once and resolves its
 *   handles. When the file is not marked ready it runs func_0E0528 on the
 *   embedded model data and gives up with 0 when that fails. For every record
 *   it clears one word, and for each group entry it takes a table handle by
 *   the entry's index, looks it up with func_0DF030 in mode 8 and stores the
 *   slot index returned by func_07CC00. The model part is then written to the
 *   output and the result is 1. A null file gives 0.
 * Evidence: func_0DF030 looks up the current WAD first and then the global
 *   table, and func_07CC00 turns the found item into a slot index. That the
 *   items of mode 8 are textures is a reading of the mode number, not proven
 *   by this body.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E06C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E06C0 */
typedef struct Group {
    unsigned short cnt;
    unsigned short pad;
    unsigned short idx[8];
    unsigned short out[8];
    int tail[6];
} Group;

typedef struct Rec {
    char pad[0x60];
    int z;
    char pad2[0x6C - 0x64];
    unsigned int ngroups;
    Group grp[2];
    char tail[0xF8 - 0xE8];
} Rec;

typedef struct Ent {
    unsigned int handle;
    char pad[0x14 - 4];
} Ent;

typedef struct Sub {
    char pad[8];
    unsigned int nrecs;
    Rec *recs;
    char pad2[4];
    Ent *table;
} Sub;

typedef struct Obj {
    char pad[4];
    char data[0x64];
    int arg;
    char pad2[0x78 - 0x6C];
    int ready;
    char pad3[0xC0 - 0x7C];
    Sub sub;
} Obj;

extern int func_0E0528(Sub *s, char *data);
extern void func_0CA468(int a, int b);
extern void *func_0DF030(unsigned int signature, int type);
extern unsigned int func_07CC00(char *item);

int func_0E06C0(Obj *o, Sub **out)
{
    Sub *sub;
    unsigned int i;
    unsigned int j;
    int k;

    if (o == 0)
        return 0;
    if (o->ready == 0) {
        if (func_0E0528(&o->sub, o->data) == 0)
            return 0;
        o->ready = 1;
    }
    sub = &o->sub;
    func_0CA468(6, o->arg);
    for (i = 0; i < sub->nrecs; i++) {
        sub->recs[i].z = 0;
        for (j = 0; j < sub->recs[i].ngroups; j++) {
            for (k = 0; k < sub->recs[i].grp[j].cnt; k++) {
                sub->recs[i].grp[j].out[k] =
                    func_07CC00(func_0DF030(sub->table[sub->recs[i].grp[j].idx[k]].handle, 8));
            }
        }
    }
    *out = sub;
    return 1;
}
