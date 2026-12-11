/* USA LEVEL_01:039B58, 376-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 344 bytes;
 * first difference +0x0 (frame size). No matching credit.
 * The control flow, calls and stores match. Retail keeps three separate
 * induction pointers to the slot's matrix block (one per use: each call and the
 * stored pointer), so it needs nine saved registers and keeps the source entry in
 * a stack slot; ee-gcc combines the three into one pointer here and the frame,
 * saves and registers shift. Local pointer, explicit-address and cast forms, and the
 * other profiles, still combine them.
 * Reopen with a form that keeps the three matrix-block addresses as distinct
 * induction values.
 */

/* LEVEL_01:0x039B58 -- for each of the six slots of an owner that holds a live model, refreshes the slot's 32 matrices from its model part (or, for a source variant, from the source's part remap), then installs the matrix callback, the owner and the matrix block on the slot's body. */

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
    void (*callback)(char *record);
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

extern void func_08C420(char *object, int value);
extern int func_08C078(Part *o, unsigned char *a1, Mat *out, unsigned idx, int flag);
extern void func_039B18(char *record);

void func_039B58(Self *self, Inst *src)
{
    Entry *srcEntry = &src->cls->entries[src->entry];
    unsigned variant = src->body->variant;
    unsigned i;

    for (i = 0; i < 6; i++) {
        Inst *inst = self->slots[i];
        Entry *entry;

        if (inst == 0)
            continue;
        entry = &inst->cls->entries[inst->entry];
        func_08C420((char *)inst->body, 0);
        if (entry->model->parts[0]->f10 == 0)
            continue;
        if (variant == 0)
            func_08C078(entry->model->parts[variant], 0, self->mats[i], 32, 1);
        else
            func_08C078(entry->model->parts[0], srcEntry->model->parts[variant]->f14, self->mats[i], 32, 1);
        self->slots[i]->body->callback = func_039B18;
        self->slots[i]->body->owner = self;
        self->slots[i]->body->mats = self->mats[i];
    }
}
