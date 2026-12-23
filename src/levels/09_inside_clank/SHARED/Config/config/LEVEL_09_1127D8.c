/* RAC5 role
 * Symbol: func_1127D8
 * Name: ParseConfigEntryValues
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: medium
 * Behavior: Converts the value lines of one configuration entry. It looks
 *   for a line that ends in a colon, which opens a nested block, and hands
 *   that block to the nested entries. The remaining lines are converted
 *   according to the type of the entry, either into one value, a four-part
 *   vector or a newly allocated array, and the entry is marked as found when
 *   the last conversion succeeded.
 * Evidence: The lines are the 512-byte rows of D_00318F70, func_1121F0
 *   parses a nested block, func_108B90 allocates the arrays and func_111D40,
 *   func_111DB8, func_111E38, func_111EB8, func_111FC0 and func_112048 convert
 *   one text each. The game also stores the wanted number of values and never
 *   reads it back; the test written for it here is an assumption.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1127D8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1127D8 */
typedef struct Entry {
    char *name;
    void *target;
    int count;
    int type;
    unsigned char found;
    struct Entry *children;
    int child_count;
    float minimum;
    float maximum;
} Entry;

typedef struct {
    float x, y, z, w;
} Vec4;

extern char D_00318F70[][512];
extern char D_00201358[];

extern unsigned int strlen(const char *text);
extern void func_1121F0(Entry *entries, int count, int first, int last, int context);
extern void *func_108B90(int size, int type, char *file, int line);
extern unsigned int func_1D50E0(float value);
extern int func_111D40(const char *text, int *value, int minimum, int maximum, int context);
extern int func_111DB8(const char *text, unsigned int *value, unsigned int minimum, unsigned int maximum, int context);
extern int func_111E38(const char *text, float *value, int context, float minimum, float maximum);
extern int func_111EB8(const char *text, unsigned char *value, int context);
extern int func_111FC0(const char *text, char **value, int context);
extern int func_112048(const char *x, const char *y, const char *z, const char *w, Vec4 *value, int context, float minimum, float maximum);

void func_1127D8(Entry *entries, int index, int line_count, int context)
{
    Entry *entry = &entries[index];
    int result = 0;
    int available = line_count;
    int block = -1;
    int needed;
    int i;

    entry->count = 0;
    for (i = 0; i < line_count; i++) {
        if (D_00318F70[i][strlen(D_00318F70[i]) - 1] == ':') {
            available = i;
            block = available;
            break;
        }
    }
    if (entry->found)
        return;
    if (block != -1)
        func_1121F0(entry->children, entry->child_count, block, line_count, context);
    needed = entry->type == 5 ? 4 : 1;
    if (available < needed)
        return;
    entry->count = needed;
    switch (entry->type) {
    case 0:
        result = func_111D40(D_00318F70[0], entry->target, entry->minimum, entry->maximum, context);
        break;
    case 1: {
        unsigned int *target = entry->target;

        result = func_111DB8(D_00318F70[0], target, func_1D50E0(entry->minimum), func_1D50E0(entry->maximum), context);
        break;
    }
    case 2:
        result = func_111E38(D_00318F70[0], entry->target, context, entry->minimum, entry->maximum);
        break;
    case 3:
        result = func_111EB8(D_00318F70[0], entry->target, context);
        break;
    case 4:
        result = func_111FC0(D_00318F70[0], entry->target, context);
        break;
    case 5:
        result = func_112048(D_00318F70[0], D_00318F70[1], D_00318F70[2], D_00318F70[3], entry->target, context, entry->minimum, entry->maximum);
        break;
    case 6: {
        int *values = func_108B90(available * 4, 0, D_00201358, 0x33E);
        int j;

        *(int **)entry->target = values;
        entry->count = available;
        for (j = 0; j < available && D_00318F70[j][strlen(D_00318F70[j]) - 1] != ':'; j++)
            result = func_111D40(D_00318F70[j], &values[j], entry->minimum, entry->maximum, context);
        break;
    }
    case 7: {
        unsigned int *values = func_108B90(available * 4, 0, D_00201358, 0x34F);
        int j;

        *(unsigned int **)entry->target = values;
        entry->count = available;
        for (j = 0; j < available && D_00318F70[j][strlen(D_00318F70[j]) - 1] != ':'; j++)
            result = func_111DB8(D_00318F70[j], &values[j], func_1D50E0(entry->minimum), func_1D50E0(entry->maximum), context);
        break;
    }
    case 8: {
        float *values = func_108B90(available * 4, 0, D_00201358, 0x360);
        int j;

        *(float **)entry->target = values;
        entry->count = available;
        for (j = 0; j < available && D_00318F70[j][strlen(D_00318F70[j]) - 1] != ':'; j++)
            result = func_111E38(D_00318F70[j], &values[j], context, entry->minimum, entry->maximum);
        break;
    }
    case 9: {
        char **values = func_108B90(available * 4, 0, D_00201358, 0x372);
        int j;

        if (values == 0)
            return;
        *(char ***)entry->target = values;
        entry->count = available;
        for (j = 0; j < available && D_00318F70[j][strlen(D_00318F70[j]) - 1] != ':'; j++)
            result = func_111FC0(D_00318F70[j], &values[j], context);
        break;
    }
    default:
        result = 0;
        break;
    }
    /* The wanted count is tested after the conversion and nobody reads the outcome: the retail code still stores
     * that count on the stack before the conversion and never loads it again. The exact original test is not known. */
    if (result == 0 && needed > 1)
        result = 0; /* FAKEMATCH: the branch changes nothing; it only accounts for the wanted count that retail stores and never loads; without it 45 of 319 words differ */
    if (result)
        entry->found = 1;
}
