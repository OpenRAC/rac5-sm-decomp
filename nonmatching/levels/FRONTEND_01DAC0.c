/*
 * USA FRONTEND.REL:0x01DAC0, 1304 bytes. A targeted local link reproduced
 * 1304/1304 body bytes and the 88-byte read-only section at 0x109640 with
 * pinned and the GNU EE assembler at -O2 -G0.
 * The focused replay reproduced all 21 USA modules with unpinned tools. No
 * matching credit. Reopen for pinned qualification and review of applicable
 * placements.
 */
/* FRONTEND:0x01DAC0, 1304 bytes. Serializes a menu entry and its child fields. */
typedef struct Entry {
    char *name;
    void *values;
    int count;
    int type;
    unsigned char found;
    struct Entry *children;
    int childCount;
} Entry;

typedef char EntrySizeMustBe28[(sizeof(Entry) == 28) ? 1 : -1];

typedef struct BooleanTrue {
    unsigned int prefix;
    unsigned char end;
} BooleanTrue;

typedef struct BooleanFalse {
    unsigned int prefix;
    unsigned short end;
} BooleanFalse;

typedef union Line {
    char text[512];
    BooleanTrue yes;
    BooleanFalse no;
} Line;

extern char D_00109528[], D_00109530[], D_00109568[];
extern BooleanTrue D_00109538;
extern BooleanFalse D_00109550;
extern char D_00109600[], D_00109608[], D_00109610[];
extern char D_00109618[], D_00109620[], D_00109628[];
extern void *func_01C870(int size, int assetType, char *file, int line);
extern void func_01C8A8(void *block, char *file, unsigned int line);
extern double func_024140(float);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);

void func_01DAC0(char *output, Entry *entry)
{
    Line line;
    int childValue;
    int index;
    char *text;

    if (!entry->name || entry->count <= 0)
        return;

    childValue = 0;
    index = 0;
    text = (char *)func_01C870(
        ((entry->count + 2 * entry->childCount) << 9) | 128,
        0, D_00109568, 0x60E);
    line.text[0] = 0;
    text[0] = 0;
    sprintf(text, D_00109600, entry->name);

    for (; index < entry->count; ++index) {
        line.text[0] = 0;
        switch (entry->type) {
        case 0:
            sprintf(line.text, D_00109608, ((int *)entry->values)[index]);
            break;
        case 1:
            /* This type uses the child value index in the top-level loop. */
            sprintf(line.text, D_00109528, ((unsigned int *)entry->values)[childValue]);
            break;
        case 3:
            if (((unsigned char *)entry->values)[index]) {
                line.yes.prefix = D_00109538.prefix;
                line.yes.end = D_00109538.end;
            } else {
                line.no.prefix = D_00109550.prefix;
                line.no.end = D_00109550.end;
            }
            break;
        case 4:
            sprintf(line.text, D_00109610, ((char **)entry->values)[index]);
            break;
        case 6:
            sprintf(line.text, D_00109608, ((int *)entry->values)[index]);
            break;
        case 7:
            sprintf(line.text, D_00109528, ((unsigned int *)entry->values)[index]);
            break;
        case 2:
        case 5:
        case 8:
            sprintf(line.text, D_00109530, func_024140(((float *)entry->values)[index]));
            break;
        case 9:
            sprintf(line.text, D_00109610, (*(char ***)entry->values)[index]);
            break;
        }
        strcat(text, line.text);
        strcat(text, D_00109618);
    }

    for (index = 0; index < entry->childCount; ++index) {
        line.text[0] = 0;
        strcat(text, D_00109618);
        for (childValue = 0; childValue < entry->children[index].count; ++childValue) {
            strcat(text, entry->children[index].name);
            strcat(text, D_00109620);
            switch (entry->children[index].type) {
            case 0:
                sprintf(line.text, D_00109608, ((int *)entry->children[index].values)[childValue]);
                break;
            case 3:
                if (((unsigned char *)entry->children[index].values)[childValue]) {
                    line.yes.prefix = D_00109538.prefix;
                    line.yes.end = D_00109538.end;
                } else {
                    line.no.prefix = D_00109550.prefix;
                    line.no.end = D_00109550.end;
                }
                break;
            case 4:
                sprintf(line.text, D_00109610, ((char **)entry->children[index].values)[childValue]);
                break;
            case 6:
                sprintf(line.text, D_00109608, ((int *)entry->children[index].values)[childValue]);
                break;
            case 1:
            case 7:
                sprintf(line.text, D_00109528, ((unsigned int *)entry->children[index].values)[childValue]);
                break;
            case 2:
            case 5:
            case 8:
                sprintf(line.text, D_00109530,
                        func_024140(((float *)entry->children[index].values)[childValue]));
                break;
            case 9:
                strcpy(line.text, (*(char ***)entry->children[index].values)[childValue]);
                /* This branch reuses the child cursor to format the parent values. */
                for (childValue = 0; childValue < entry->count; ++childValue)
                    sprintf(line.text, D_00109610, (*(char ***)entry->values)[childValue]);
                break;
            }
            strcat(text, line.text);
            strcat(text, D_00109618);
        }
    }
    strcat(text, D_00109628);
    strcat(output, text);
    func_01C8A8(text, 0, 0);
    entry->found = 1;
}
