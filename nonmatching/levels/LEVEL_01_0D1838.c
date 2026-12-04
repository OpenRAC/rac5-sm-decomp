/*
 * USA LEVEL_01.REL, func_0D1838.
 * 384 retail bytes, 356 linked bytes, first difference at +0x38.
 * Reopen when the selected-row layout and the capacity selection join are confirmed.
 */

typedef struct {
    char pad_00[0x24];
    unsigned int kind;
    char pad_28[0x0C];
    unsigned int limit[3];
} Selection;

typedef struct {
    char pad_00[0x1C68];
    unsigned int capacity;
} LevelState;

extern int D_0032CB18[];
extern LevelState *D_001F3FAC;
extern unsigned int D_002045E4;
extern unsigned char D_002045E8;
extern unsigned char D_002045E0;
extern int D_002045DC;
extern int D_002046FC;

extern int func_0D9220(int *state);
extern char *func_024670(unsigned int kind, int index);
extern unsigned int func_088020(int mask);
extern int func_087FC8(int mask);
extern int func_0DA668(char *state);
extern int func_0B6020(int index);
extern void func_0D9798(int *state, int held, unsigned int pressed);

void func_0D1838(void *selection)
{
    Selection *current;
    unsigned int pressed;
    int held;

    current = (Selection *)func_0D9220(D_0032CB18);
    if (current != 0 && func_024670(current->kind, -1) != 0) {
        int mode = D_0032CB18[5];
        if (mode == 1)
            goto use_middle;
        if (mode == 0)
            goto use_first;
        if (mode == 2)
            goto use_last;
        D_002045E4 = 0;
        goto update;
    use_first:
        D_002045E4 = current->limit[0];
        goto update;
    use_middle:
        D_002045E4 = current->limit[1];
        goto update;
    use_last:
        D_002045E4 = current->limit[2];
    }

update:
    if (D_001F3FAC->capacity >= D_002045E4 && D_002045E8 != 0)
        D_002045E0 = 1;
    else
        D_002045E0 = 0;

    pressed = func_088020(0x6B10);
    held = func_087FC8(0x6B10);
    if (pressed & 0x1008) {
        D_002045DC = 3;
        return;
    }

    if (func_0DA668((char *)D_0032CB18) == 1 &&
        (pressed & 0x4000) && D_002045E0 != 0) {
        func_0B6020(1);
        D_002046FC = 1;
    } else {
        func_0D9798(D_0032CB18, held, pressed);
    }
}
