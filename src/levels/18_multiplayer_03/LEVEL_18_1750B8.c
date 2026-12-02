/* LEVEL_18:0x1750B8 -- placement copy of LEVEL_16_171F30.c: runs the handler on the linked draw object of every flagged, active 0x80-byte record of an object's record table. */
typedef struct RenderObject RenderObject;

typedef struct Link {
    char pad00[4];
    RenderObject *object;
} Link;

typedef struct Info {
    char pad00[0x36];
    unsigned char b36;
} Info;

typedef struct Rec {
    char pad00[0x45];
    unsigned char active;
    char pad46[0x54 - 0x46];
    Link *link;
    Info *info;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    char pad68[0x80 - 0x68];
} Rec;

typedef struct Obj {
    char pad00[0xC];
    Rec *recs;
    char pad10[0x30 - 0x10];
    int count;
} Obj;

extern void func_149790(RenderObject *object, int entryIndex);

void func_1750B8(Obj *o)
{
    Rec *p;
    Rec *end;

    p = o->recs;
    end = p + o->count;
    for (; p != end; p++) {
        if (p->flags & 1) {
            if (p->active != 0) {
                func_149790(p->link->object, p->info->b36);
            }
        }
    }
}
