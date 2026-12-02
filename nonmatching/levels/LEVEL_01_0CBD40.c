/*
 * USA LEVEL_01.REL, func_0CBD40.
 * 480 retail bytes, 472 linked bytes, first difference at +0x2C.
 * Reopen when the scene settings layout and the scheduling of the asset and row traversals are understood.
 */

typedef struct {
    int group;
    int entry;
} Selection;

typedef struct {
    char pad_00[0x20];
    int entry;
    char pad_24[0x10];
} Asset;

typedef struct {
    char pad_00[4];
    Asset *entries;
    char pad_08[0x34];
    unsigned char count;
} AssetList;

typedef struct {
    char pad_00[0x40];
    AssetList *list;
} AssetGroup;

typedef struct {
    char pad_00[0x864];
    int values[8];
} LevelState;

extern LevelState *D_001F3FAC;
extern AssetGroup *D_00201638;
extern AssetList *D_0020163C;
extern Asset *D_00201640;
extern unsigned char D_00201644;
extern int D_00201618[8];
extern int D_0020160C;
extern int D_00201610;
extern int D_00201614;
extern int D_00201698[3][6];
extern int D_001FCA08;

extern char *func_024670(unsigned int kind, int index);
extern int func_080560(int group);
extern int func_0AE658(unsigned int index, int enable);

void func_0CBD40(void)
{
    Selection *selection;
    AssetList *list;
    unsigned int row;
    unsigned int column;
    unsigned int i;

    D_00201640 = 0;
    D_00201644 = 0;
    D_0020163C = 0;
    D_00201638 = 0;
    for (i = 0; i < 8; i++)
        D_00201618[i] = D_001F3FAC->values[i];

    selection = (Selection *)func_024670(4, -1);
    if (selection != 0) {
        D_00201638 = (AssetGroup *)func_080560(selection->group);
        if (D_00201638 != 0) {
            D_0020163C = D_00201638->list;
            list = D_0020163C;
            if (list != 0 && list->count != 0) {
                int j = 0;
                do {
                    Asset *entry = &list->entries[j];
                    if (entry->entry == selection->entry)
                        D_00201640 = entry;
                    ++j;
                } while (j < list->count);
            }
        }
    }

    D_00201610 = -1;
    D_0020160C = -1;
    if (D_001FCA08 != 0) {
        for (row = 0; row < 3; row++) {
            unsigned int id = 0x425 + 6 * row;
            for (column = 0; column < 6; column++, id++) {
                if (D_001FCA08 == D_00201698[row][column]) {
                    D_0020160C = column;
                    D_00201610 = row;
                }
                func_0AE658(id, 0);
            }
        }
    }
    func_0AE658(D_00201614, 1);
    func_0AE658(0x44A, 0);
}
