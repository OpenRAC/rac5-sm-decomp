/* LEVEL_04:0x1C61B0 -- for selector values 0 to 5 writes a preset word into the nested record and stores a masked copy into the object; other selectors do nothing. */

typedef struct {
    char pad_00[0x24];
    unsigned int v_24;
} Sub;

typedef struct {
    char pad_00[0x58];
    Sub *sub_58;
    char pad_5C[0x10];
    unsigned int out_6C;
} Obj;

void func_1C61B0(Obj *o, int sel)
{
    Sub *s;

    s = o->sub_58;
    switch (sel & 0xFF) {
    case 0:
        s->v_24 = 0xCC00FF00;
        break;
    case 1:
        s->v_24 = 0xCC0077FF;
        break;
    case 2:
        s->v_24 = 0xCCFFFFFF;
        break;
    case 3:
        s->v_24 = 0xCCFFFF00;
        break;
    case 4:
        s->v_24 = 0xCCFF00FF;
        break;
    case 5:
        s->v_24 = 0xCCFF0000;
        break;
    default:
        return;
    }
    o->out_6C = s->v_24 & 0xAAFFFFFF;
}
