/* USA LEVEL_20.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_04DBB8.c
   (LEVEL_01.REL 0x04DBB8), placed at 0x042B68..+60. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x04DBB8 -- clears a halfword of the record, then calls the state helper with the first non-empty of two state words. */
typedef struct { char pad00[0x102]; unsigned short h102; } Obj;
extern void func_01E398(Obj *o, int state);

void func_04DBB8(char *record)
{
    int first;

    *(unsigned short *)(record + 0x102) = 0;
    first = *(int *)(record + 0xDB4);
    if (first != 0) {
        func_01E398((Obj *)record, first);
    } else {
        func_01E398((Obj *)record, *(int *)(record + 0x9A8));
    }
}
