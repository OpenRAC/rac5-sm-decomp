/* RAC5 role
 * Symbol: func_0F8830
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
 *   block from func_0EEBF0, whose arguments include the name of the source
 *   file SHARED/Config/config.cpp, and func_0EEC78 releases it. The types 8
 *   and 9 have no known names.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0F8830; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0F8830 */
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

extern char D_001CDB58[], D_001CDB60[], D_001CDB98[];
extern BooleanTrue D_001CDB68;
extern BooleanFalse D_001CDB80;
extern char D_001CDC30[], D_001CDC38[], D_001CDC40[];
extern char D_001CDC48[], D_001CDC50[], D_001CDC58[];
extern void *func_0EEBF0(int size, int assetType, char *file, int line);
extern void func_0EEC78(void *block, char *file, unsigned int line);
extern double func_198280(float);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);

void func_0F8830(char *output, Entry *entry)
{
    Line line;
    int childValue;
    int index;
    char *text;

    if (!entry->name || entry->count <= 0)
        return;

    childValue = 0;
    index = 0;
    text = (char *)func_0EEBF0(
        ((entry->count + 2 * entry->childCount) << 9) | 128,
        0, D_001CDB98, 0x60E);
    line.text[0] = 0;
    text[0] = 0;
    sprintf(text, D_001CDC30, entry->name);

    for (; index < entry->count; ++index) {
        line.text[0] = 0;
        switch (entry->type) {
        case 0:
            sprintf(line.text, D_001CDC38, ((int *)entry->values)[index]);
            break;
        case 1:
            /* This type uses the child value index in the top-level loop. */
            sprintf(line.text, D_001CDB58, ((unsigned int *)entry->values)[childValue]);
            break;
        case 3:
            if (((unsigned char *)entry->values)[index]) {
                line.yes.prefix = D_001CDB68.prefix;
                line.yes.end = D_001CDB68.end;
            } else {
                line.no.prefix = D_001CDB80.prefix;
                line.no.end = D_001CDB80.end;
            }
            break;
        case 4:
            sprintf(line.text, D_001CDC40, ((char **)entry->values)[index]);
            break;
        case 6:
            sprintf(line.text, D_001CDC38, ((int *)entry->values)[index]);
            break;
        case 7:
            sprintf(line.text, D_001CDB58, ((unsigned int *)entry->values)[index]);
            break;
        case 2:
        case 5:
        case 8:
            sprintf(line.text, D_001CDB60, func_198280(((float *)entry->values)[index]));
            break;
        case 9:
            sprintf(line.text, D_001CDC40, (*(char ***)entry->values)[index]);
            break;
        }
        strcat(text, line.text);
        strcat(text, D_001CDC48);
    }

    for (index = 0; index < entry->childCount; ++index) {
        line.text[0] = 0;
        strcat(text, D_001CDC48);
        for (childValue = 0; childValue < entry->children[index].count; ++childValue) {
            strcat(text, entry->children[index].name);
            strcat(text, D_001CDC50);
            switch (entry->children[index].type) {
            case 0:
                sprintf(line.text, D_001CDC38, ((int *)entry->children[index].values)[childValue]);
                break;
            case 3:
                if (((unsigned char *)entry->children[index].values)[childValue]) {
                    line.yes.prefix = D_001CDB68.prefix;
                    line.yes.end = D_001CDB68.end;
                } else {
                    line.no.prefix = D_001CDB80.prefix;
                    line.no.end = D_001CDB80.end;
                }
                break;
            case 4:
                sprintf(line.text, D_001CDC40, ((char **)entry->children[index].values)[childValue]);
                break;
            case 6:
                sprintf(line.text, D_001CDC38, ((int *)entry->children[index].values)[childValue]);
                break;
            case 1:
            case 7:
                sprintf(line.text, D_001CDB58, ((unsigned int *)entry->children[index].values)[childValue]);
                break;
            case 2:
            case 5:
            case 8:
                sprintf(line.text, D_001CDB60,
                        func_198280(((float *)entry->children[index].values)[childValue]));
                break;
            case 9:
                strcpy(line.text, (*(char ***)entry->children[index].values)[childValue]);
                /* This branch reuses the child cursor to format the parent values. */
                for (childValue = 0; childValue < entry->count; ++childValue)
                    sprintf(line.text, D_001CDC40, (*(char ***)entry->values)[childValue]);
                break;
            }
            strcat(text, line.text);
            strcat(text, D_001CDC48);
        }
    }
    strcat(text, D_001CDC58);
    strcat(output, text);
    func_0EEC78(text, 0, 0);
    entry->found = 1;
}
