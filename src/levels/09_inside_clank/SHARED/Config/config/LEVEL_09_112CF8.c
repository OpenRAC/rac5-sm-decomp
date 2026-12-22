/* RAC5 role
 * Symbol: func_112CF8
 * Name: WriteConfigEntry
 * Kind: descriptive
 * Subsystem: Config / Text output
 * Confidence: high
 * Behavior: Appends the text form of one configuration entry to an output
 *   string. Writes the name, then each value in the format of its type, then
 *   the name and the values of every child entry, and marks the entry as
 *   found. Entries without a name or without values are skipped.
 * Evidence: The value type selects the format strings for integers, floats
 *   and strings and the two fixed words for a boolean. The text is built in a
 *   block from func_108B90, whose arguments include the name of the source
 *   file SHARED/Config/config.cpp, and func_108C18 releases it. The types 8
 *   and 9 have no known names.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x112CF8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x112CF8 */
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

extern char D_00201318[], D_00201320[], D_00201358[];
extern BooleanTrue D_00201328;
extern BooleanFalse D_00201340;
extern char D_002013F0[], D_002013F8[], D_00201400[];
extern char D_00201408[], D_00201410[], D_00201418[];
extern void *func_108B90(int size, int assetType, char *file, int line);
extern void func_108C18(void *block, char *file, unsigned int line);
extern double func_1D51A8(float);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);

void func_112CF8(char *output, Entry *entry)
{
    Line line;
    int childValue;
    int index;
    char *text;

    if (!entry->name || entry->count <= 0)
        return;

    childValue = 0;
    index = 0;
    text = (char *)func_108B90(
        ((entry->count + 2 * entry->childCount) << 9) | 128,
        0, D_00201358, 0x60E);
    line.text[0] = 0;
    text[0] = 0;
    sprintf(text, D_002013F0, entry->name);

    for (; index < entry->count; ++index) {
        line.text[0] = 0;
        switch (entry->type) {
        case 0:
            sprintf(line.text, D_002013F8, ((int *)entry->values)[index]);
            break;
        case 1:
            /* This type uses the child value index in the top-level loop. */
            sprintf(line.text, D_00201318, ((unsigned int *)entry->values)[childValue]);
            break;
        case 3:
            if (((unsigned char *)entry->values)[index]) {
                line.yes.prefix = D_00201328.prefix;
                line.yes.end = D_00201328.end;
            } else {
                line.no.prefix = D_00201340.prefix;
                line.no.end = D_00201340.end;
            }
            break;
        case 4:
            sprintf(line.text, D_00201400, ((char **)entry->values)[index]);
            break;
        case 6:
            sprintf(line.text, D_002013F8, ((int *)entry->values)[index]);
            break;
        case 7:
            sprintf(line.text, D_00201318, ((unsigned int *)entry->values)[index]);
            break;
        case 2:
        case 5:
        case 8:
            sprintf(line.text, D_00201320, func_1D51A8(((float *)entry->values)[index]));
            break;
        case 9:
            sprintf(line.text, D_00201400, (*(char ***)entry->values)[index]);
            break;
        }
        strcat(text, line.text);
        strcat(text, D_00201408);
    }

    for (index = 0; index < entry->childCount; ++index) {
        line.text[0] = 0;
        strcat(text, D_00201408);
        for (childValue = 0; childValue < entry->children[index].count; ++childValue) {
            strcat(text, entry->children[index].name);
            strcat(text, D_00201410);
            switch (entry->children[index].type) {
            case 0:
                sprintf(line.text, D_002013F8, ((int *)entry->children[index].values)[childValue]);
                break;
            case 3:
                if (((unsigned char *)entry->children[index].values)[childValue]) {
                    line.yes.prefix = D_00201328.prefix;
                    line.yes.end = D_00201328.end;
                } else {
                    line.no.prefix = D_00201340.prefix;
                    line.no.end = D_00201340.end;
                }
                break;
            case 4:
                sprintf(line.text, D_00201400, ((char **)entry->children[index].values)[childValue]);
                break;
            case 6:
                sprintf(line.text, D_002013F8, ((int *)entry->children[index].values)[childValue]);
                break;
            case 1:
            case 7:
                sprintf(line.text, D_00201318, ((unsigned int *)entry->children[index].values)[childValue]);
                break;
            case 2:
            case 5:
            case 8:
                sprintf(line.text, D_00201320,
                        func_1D51A8(((float *)entry->children[index].values)[childValue]));
                break;
            case 9:
                strcpy(line.text, (*(char ***)entry->children[index].values)[childValue]);
                /* This branch reuses the child cursor to format the parent values. */
                for (childValue = 0; childValue < entry->count; ++childValue)
                    sprintf(line.text, D_00201400, (*(char ***)entry->values)[childValue]);
                break;
            }
            strcat(text, line.text);
            strcat(text, D_00201408);
        }
    }
    strcat(text, D_00201418);
    strcat(output, text);
    func_108C18(text, 0, 0);
    entry->found = 1;
}
