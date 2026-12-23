/* RAC5 role
 * Symbol: func_02E420
 * Name: RefreshPlayerPartMatrices
 * Kind: descriptive
 * Subsystem: Player / Body parts
 * Confidence: medium
 * Behavior: Goes through the six body part slots of a player. For every slot
 *   with a live part it refreshes the 32 bone matrices, through the bone remap
 *   table of the source part when there is one, and installs the matrix
 *   callback, the owner and the matrix block on the part.
 * Evidence: func_0706A0 writes the matrices of a part and accepts an
 *   optional remap table, func_0708B8 clears the animation state of the part,
 *   and func_02E3E0 is stored as the callback of the part. Which body parts
 *   the six slots hold is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x02E420, LEVEL_21.REL + 0x02E420; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x02E420 */
typedef struct Mat {
    float m[12];
} Mat;

typedef struct Part {
    int f00;
    unsigned count;
    char pad08[4];
    char *f0C;
    unsigned char *f10;
    unsigned char *f14;
} Part;

typedef struct Model {
    char pad00[0x20];
    Part *parts[1];
} Model;

typedef struct Entry {
    char pad00[4];
    Model *model;
    char pad08[0x34 - 0x08];
} Entry;

typedef struct Class {
    char pad00[4];
    Entry *entries;
} Class;

typedef struct Self Self;

typedef struct Body {
    char pad00[0x0C];
    unsigned variant;
    char pad10[0xD4 - 0x10];
    void (*callback)(char *record, void *unused);
    Self *owner;
    char padDC[0xE4 - 0xDC];
    Mat *mats;
} Body;

typedef struct Inst {
    char pad00[0x40];
    Class *cls;
    unsigned char entry;
    char pad45[3];
    Body *body;
} Inst;

struct Self {
    char pad00[0x5B8];
    Inst *slots[6];
    char pad5D0[0x15F0 - 0x5D0];
    Mat mats[6][32];
};

extern void func_0708B8(char *object, int value);
extern int func_0706A0(Part *o, unsigned char *a1, Mat *out, unsigned idx, int flag);
extern void func_02E3E0(char *record, void *unused);

static inline Entry *GetEntry(Inst *inst)
{
    return &inst->cls->entries[inst->entry];
}

void func_02E420(Self *self, Inst *src)
{
    Entry *srcEntry = GetEntry(src);
    unsigned kind = src->body->variant;
    unsigned part = src->body->variant;
    unsigned i;

    for (i = 0; i < 6; i++) {
        if (self->slots[i]) {
            Entry *entry = GetEntry(self->slots[i]);

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0708B8((char *)self->slots[i]->body, 0);
            } while (0);
            if (entry->model->parts[0]->f10) {
                if (kind == 0)
                    func_0706A0(entry->model->parts[part], 0, self->mats[i], 32, 1);
                else
                    func_0706A0(entry->model->parts[0], srcEntry->model->parts[part]->f14, self->mats[i], 32, 1);
                self->slots[i]->body->callback = func_02E3E0;
                self->slots[i]->body->owner = self;
                self->slots[i]->body->mats = self->mats[i];
            }
        }
    }
}
