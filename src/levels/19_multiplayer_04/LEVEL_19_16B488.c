/* LEVEL_19:0x16B488 -- placement copy of LEVEL_03_1AE218.c: relocates the record's table offset, resolves its handle, copies the two optional floats into the handle and clears the pending word; returns 1 when the handle resolved. */
extern int D_001B5A24;

struct WAD_FILE_SOUND_BLOCK {
    unsigned int signature;
    char reserved_04[0xC];
    unsigned int flags;
    float value_14;
    float value_18;
    float value_1c;
    float value_20;
    int cleared_24;
};

struct Rec {
    int key;
    int table;
    struct WAD_FILE_SOUND_BLOCK *handle;
    int pending;
    float f10;
    float f14;
};

struct Obj {
    char pad00[0x54];
    struct Rec *rec;
};

extern struct GDE_Sound *func_107538(unsigned int signature);

int func_16B488(struct Obj *o)
{
    struct Rec *r = o->rec;

    if (r->table != 0) {
        r->table = D_001B5A24 + r->table;
    }
    r->handle = ((struct WAD_FILE_SOUND_BLOCK *)func_107538(r->key));
    if (r->handle == 0) {
        return 0;
    }
    if (r->f10 != 0.0f) {
        r->handle->value_18 = r->f10;
    }
    if (r->f14 != 0.0f) {
        r->handle->value_1c = r->f14;
    }
    r->pending = 0;
    return 1;
}
