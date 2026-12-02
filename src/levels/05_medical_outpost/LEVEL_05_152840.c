/* LEVEL_05:0x152840 -- placement copy of LEVEL_01_159040.c: when the object is not the current global object, asks the record's handle whether the named entry exists and sets the 0x200000 flag, then runs the follow-up helper if the flag is set. */
typedef struct Rec {
    int handle;
} Rec;

typedef struct Obj {
    char pad_00[0x54];
    Rec *rec;
    char pad_58[0x64 - 0x58];
    unsigned int flags;
} Obj;

extern Obj *D_001F64C4;
extern void *func_0198F0(void);
struct TriggerVolume;
extern int func_082088(const struct TriggerVolume *volume, const float *point);
extern void func_1528C8(Obj *o);

void func_152840(Obj *o)
{
    Rec *rec;

    if (D_001F64C4 != o) {
        rec = o->rec;
        if (rec->handle != 0) {
            if (func_082088((const struct TriggerVolume *)((const void *)rec->handle), func_0198F0()) != 0)
                o->flags |= 0x200000;
        }
        if ((o->flags & 0x200000) != 0)
            func_1528C8(o);
    }
}
