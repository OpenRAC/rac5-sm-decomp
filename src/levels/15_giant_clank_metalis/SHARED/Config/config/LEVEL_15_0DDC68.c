/* RAC5 role
 * Symbol: func_0DDC68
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
 *   block from func_0D4FE0, whose arguments include the name of the source
 *   file SHARED/Config/config.cpp, and func_0D5068 releases it. The types 8
 *   and 9 have no known names.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DDC68, LEVEL_21.REL + 0x0DDC68; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DDC68 */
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

extern char D_0016BE98[], D_0016BEA0[], D_0016BED8[];
extern BooleanTrue D_0016BEA8;
extern BooleanFalse D_0016BEC0;
extern char D_0016BF70[], D_0016BF78[], D_0016BF80[];
extern char D_0016BF88[], D_0016BF90[], D_0016BF98[];
extern void *func_0D4FE0(int size, int assetType, char *file, int line);
extern void func_0D5068(void *block, char *file, unsigned int line);
extern double func_140038(float);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);

void func_0DDC68(char *output, Entry *entry)
{
    Line line;
    int childValue;
    int index;
    char *text;

    if (!entry->name || entry->count <= 0)
        return;

    childValue = 0;
    index = 0;
    text = (char *)func_0D4FE0(
        ((entry->count + 2 * entry->childCount) << 9) | 128,
        0, D_0016BED8, 0x60E);
    line.text[0] = 0;
    text[0] = 0;
    sprintf(text, D_0016BF70, entry->name);

    for (; index < entry->count; ++index) {
        line.text[0] = 0;
        switch (entry->type) {
        case 0:
            sprintf(line.text, D_0016BF78, ((int *)entry->values)[index]);
            break;
        case 1:
            /* This type uses the child value index in the top-level loop. */
            sprintf(line.text, D_0016BE98, ((unsigned int *)entry->values)[childValue]);
            break;
        case 3:
            if (((unsigned char *)entry->values)[index]) {
                line.yes.prefix = D_0016BEA8.prefix;
                line.yes.end = D_0016BEA8.end;
            } else {
                line.no.prefix = D_0016BEC0.prefix;
                line.no.end = D_0016BEC0.end;
            }
            break;
        case 4:
            sprintf(line.text, D_0016BF80, ((char **)entry->values)[index]);
            break;
        case 6:
            sprintf(line.text, D_0016BF78, ((int *)entry->values)[index]);
            break;
        case 7:
            sprintf(line.text, D_0016BE98, ((unsigned int *)entry->values)[index]);
            break;
        case 2:
        case 5:
        case 8:
            sprintf(line.text, D_0016BEA0, func_140038(((float *)entry->values)[index]));
            break;
        case 9:
            sprintf(line.text, D_0016BF80, (*(char ***)entry->values)[index]);
            break;
        }
        strcat(text, line.text);
        strcat(text, D_0016BF88);
    }

    for (index = 0; index < entry->childCount; ++index) {
        line.text[0] = 0;
        strcat(text, D_0016BF88);
        for (childValue = 0; childValue < entry->children[index].count; ++childValue) {
            strcat(text, entry->children[index].name);
            strcat(text, D_0016BF90);
            switch (entry->children[index].type) {
            case 0:
                sprintf(line.text, D_0016BF78, ((int *)entry->children[index].values)[childValue]);
                break;
            case 3:
                if (((unsigned char *)entry->children[index].values)[childValue]) {
                    line.yes.prefix = D_0016BEA8.prefix;
                    line.yes.end = D_0016BEA8.end;
                } else {
                    line.no.prefix = D_0016BEC0.prefix;
                    line.no.end = D_0016BEC0.end;
                }
                break;
            case 4:
                sprintf(line.text, D_0016BF80, ((char **)entry->children[index].values)[childValue]);
                break;
            case 6:
                sprintf(line.text, D_0016BF78, ((int *)entry->children[index].values)[childValue]);
                break;
            case 1:
            case 7:
                sprintf(line.text, D_0016BE98, ((unsigned int *)entry->children[index].values)[childValue]);
                break;
            case 2:
            case 5:
            case 8:
                sprintf(line.text, D_0016BEA0,
                        func_140038(((float *)entry->children[index].values)[childValue]));
                break;
            case 9:
                strcpy(line.text, (*(char ***)entry->children[index].values)[childValue]);
                /* This branch reuses the child cursor to format the parent values. */
                for (childValue = 0; childValue < entry->count; ++childValue)
                    sprintf(line.text, D_0016BF80, (*(char ***)entry->values)[childValue]);
                break;
            }
            strcat(text, line.text);
            strcat(text, D_0016BF88);
        }
    }
    strcat(text, D_0016BF98);
    strcat(output, text);
    func_0D5068(text, 0, 0);
    entry->found = 1;
}
