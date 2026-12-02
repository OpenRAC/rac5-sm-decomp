/* LEVEL_16:0x170490 -- true when the object has no attached item, the lookup for it fails, or the follow-up check fails. */
typedef struct {
    char pad_00[0x2C];
    int w2C;
} Link;

typedef struct {
    char pad_00[0x5C];
    char *item;
} Rec;

typedef struct {
    char pad_00[0x54];
    Link *link;
    Rec *rec;
} Obj;

struct TriggerVolume;
extern int func_0763F8(const struct TriggerVolume *volume, const float *point);
extern int func_170290(Obj *o);

int func_170490(Obj *o)
{
    Link *link;
    char *item;

    item = o->rec->item;
    link = o->link;
    if (item != 0) {
        if (func_0763F8((const struct TriggerVolume *)link->w2C, (const float *)(item + 0x30)) != 0) {
            return func_170290(o) == 0;
        }
    }
    return 1;
}
