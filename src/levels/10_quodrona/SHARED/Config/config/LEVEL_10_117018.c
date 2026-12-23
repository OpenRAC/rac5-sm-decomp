/* RAC5 role
 * Symbol: func_117018
 * Name: ReadLineOptions
 * Kind: descriptive
 * Subsystem: Configuration / Option parsing
 * Confidence: high
 * Behavior: Reads the option that starts at one word of a split
 *   configuration line. It looks the name up in the option table without
 *   regard to case, counts the words up to the next name that ends with a
 *   colon, and, when the option was not found before and enough words follow,
 *   converts them by the type of the option and marks it as found. Then it
 *   calls itself for the next option of the line. It returns nothing.
 * Evidence: D_0033ABF0 holds the words of the line in rows of 512
 *   characters, func_116A20 cleans a name before strcasecmp, and func_116B68,
 *   func_116BE0, func_116C60, func_116CE0, func_116DE8 and func_116E70 convert
 *   one value each. Types 6 to 9 allocate a list with func_10D9B8 and store
 *   its length in the option. The meaning of the context value is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x117018; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x117018 */
typedef struct {
    char *name;
    void *value;
    int count;
    int type;
    unsigned char found;
    char pad_11[3];
    float low;
    float high;
} Option;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern char D_0033ABF0[][0x200];
extern char D_002206D8[];

extern unsigned int strlen(const char *text);
extern int strcasecmp(const char *a, const char *b);
extern void func_116AC0(char *src, char *dst);
extern char *func_116A20(const char *src, char *dst);
extern void *func_10D9B8(int size, int zero, char *file, int line);
extern unsigned int func_1F42D0(float value);
extern int func_116B68(const char *text, int *value, int low, int high, int context);
extern int func_116BE0(const char *text, unsigned int *value, unsigned int low, unsigned int high, int context);
extern int func_116C60(const char *text, float *value, int context, float low, float high);
extern int func_116CE0(const char *text, char *value, int context);
extern int func_116DE8(const char *text, void **value, int context);
extern int func_116E70(const char *a, const char *b, const char *c, const char *d, Vec4 *value, int context, float low, float high);

void func_117018(Option *options, int count, int first, int end, int context)
{
    char name[0x200];
    char word[0x200];
    char key[0x200];
    int result = 0;
    int needed;
    int next = -1;
    int last = end - 1;
    int values = last - first;
    int i;
    int index;
    Option *option;

    func_116AC0(D_0033ABF0[first], word);
    func_116A20(word, key);
    /* The result is still 0 here; retail loads it from its stack slot as the first index. */
    i = result;
    if (i < 0)
        i = 0;
    for (; i < count; i++) {
        func_116A20(options[i].name, name);
        if (strcasecmp(name, key) == 0)
            break;
    }
    index = i;
    first++;
    for (i = first; i < end; i++) {
        if (D_0033ABF0[i][strlen(D_0033ABF0[i]) - 1] == ':') {
            next = i;
            values = i - first;
            break;
        }
    }
    if (index < count) {
        option = &options[index];
        if (!option->found) {
            needed = option->type == 5 ? 4 : 1;
            if (values >= needed) {
                switch (option->type) {
                case 0:
                    result = func_116B68(D_0033ABF0[first], option->value, (int)option->low, (int)option->high, context);
                    break;
                case 1:
                    {
                        unsigned int *value = option->value;

                        result = func_116BE0(D_0033ABF0[first], value, func_1F42D0(option->low), func_1F42D0(option->high), context);
                    }
                    break;
                case 2:
                    result = func_116C60(D_0033ABF0[first], option->value, context, option->low, option->high);
                    break;
                case 3:
                    result = func_116CE0(D_0033ABF0[first], option->value, context);
                    break;
                case 4:
                    result = func_116DE8(D_0033ABF0[first], option->value, context);
                    break;
                case 5:
                    result = func_116E70(D_0033ABF0[first], D_0033ABF0[first + 1], D_0033ABF0[first + 2], D_0033ABF0[first + 3], option->value, context, option->low, option->high);
                    break;
                case 6: {
                    int *list = func_10D9B8(values * sizeof(int), 0, D_002206D8, 0x278);
                    int i;

                    *(int **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_0033ABF0[i][strlen(D_0033ABF0[i]) - 1] == ':')
                            break;
                        result = func_116B68(D_0033ABF0[i], &list[i - first], (int)option->low, (int)option->high, context);
                    }
                    break;
                }
                case 7: {
                    unsigned int *list = func_10D9B8(values * sizeof(unsigned int), 0, D_002206D8, 0x289);
                    int i;

                    *(unsigned int **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_0033ABF0[i][strlen(D_0033ABF0[i]) - 1] == ':')
                            break;
                        result = func_116BE0(D_0033ABF0[i], &list[i - first], func_1F42D0(option->low), func_1F42D0(option->high), context);
                    }
                    break;
                }
                case 8: {
                    float *list = func_10D9B8(values * sizeof(float), 0, D_002206D8, 0x29A);
                    int i;

                    *(float **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_0033ABF0[i][strlen(D_0033ABF0[i]) - 1] == ':')
                            break;
                        result = func_116C60(D_0033ABF0[i], &list[i - first], context, option->low, option->high);
                    }
                    break;
                }
                case 9: {
                    void **list = func_10D9B8(values * sizeof(void *), 0, D_002206D8, 0x2AB);
                    int i;

                    *(void ***)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_0033ABF0[i][strlen(D_0033ABF0[i]) - 1] == ':')
                            break;
                        result = func_116DE8(D_0033ABF0[i], &list[i - first], context);
                    }
                    break;
                }
                default:
                    result = 0;
                    break;
                }
                if (result) {
                    option->found = 1;
                    /* More words than wanted: both values are set and not read again. Retail stores the wanted count at
                     * sp+0x614 for this test and never loads it. */
                    if (values > needed) { /* FAKEMATCH: nobody reads the two values that this branch sets; it only accounts for the wanted count that retail stores and never loads; without it the code is 8 bytes shorter */
                        result = 0;
                        values = needed;
                    }
                }
            }
        }
    }
    if (next != -1)
        func_117018(options, count, next, end, context);
}
