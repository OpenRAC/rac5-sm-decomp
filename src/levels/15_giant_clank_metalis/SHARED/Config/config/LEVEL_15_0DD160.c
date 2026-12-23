/* RAC5 role
 * Symbol: func_0DD160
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
 * Evidence: D_00248E60 holds the words of the line in rows of 512
 *   characters, func_0DCB68 cleans a name before strcasecmp, and func_0DCCB0,
 *   func_0DCD28, func_0DCDA8, func_0DCE28, func_0DCF30 and func_0DCFB8 convert
 *   one value each. Types 6 to 9 allocate a list with func_0D4FE0 and store
 *   its length in the option. The meaning of the context value is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DD160, LEVEL_21.REL + 0x0DD160; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DD160 */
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

extern char D_00248E60[][0x200];
extern char D_0016BED8[];

extern unsigned int strlen(const char *text);
extern int strcasecmp(const char *a, const char *b);
extern void func_0DCC08(char *src, char *dst);
extern char *func_0DCB68(const char *src, char *dst);
extern void *func_0D4FE0(int size, int zero, char *file, int line);
extern unsigned int func_13FF70(float value);
extern int func_0DCCB0(const char *text, int *value, int low, int high, int context);
extern int func_0DCD28(const char *text, unsigned int *value, unsigned int low, unsigned int high, int context);
extern int func_0DCDA8(const char *text, float *value, int context, float low, float high);
extern int func_0DCE28(const char *text, char *value, int context);
extern int func_0DCF30(const char *text, void **value, int context);
extern int func_0DCFB8(const char *a, const char *b, const char *c, const char *d, Vec4 *value, int context, float low, float high);

void func_0DD160(Option *options, int count, int first, int end, int context)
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

    func_0DCC08(D_00248E60[first], word);
    func_0DCB68(word, key);
    /* The result is still 0 here; retail loads it from its stack slot as the first index. */
    i = result;
    if (i < 0)
        i = 0;
    for (; i < count; i++) {
        func_0DCB68(options[i].name, name);
        if (strcasecmp(name, key) == 0)
            break;
    }
    index = i;
    first++;
    for (i = first; i < end; i++) {
        if (D_00248E60[i][strlen(D_00248E60[i]) - 1] == ':') {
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
                    result = func_0DCCB0(D_00248E60[first], option->value, (int)option->low, (int)option->high, context);
                    break;
                case 1:
                    {
                        unsigned int *value = option->value;

                        result = func_0DCD28(D_00248E60[first], value, func_13FF70(option->low), func_13FF70(option->high), context);
                    }
                    break;
                case 2:
                    result = func_0DCDA8(D_00248E60[first], option->value, context, option->low, option->high);
                    break;
                case 3:
                    result = func_0DCE28(D_00248E60[first], option->value, context);
                    break;
                case 4:
                    result = func_0DCF30(D_00248E60[first], option->value, context);
                    break;
                case 5:
                    result = func_0DCFB8(D_00248E60[first], D_00248E60[first + 1], D_00248E60[first + 2], D_00248E60[first + 3], option->value, context, option->low, option->high);
                    break;
                case 6: {
                    int *list = func_0D4FE0(values * sizeof(int), 0, D_0016BED8, 0x278);
                    int i;

                    *(int **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_00248E60[i][strlen(D_00248E60[i]) - 1] == ':')
                            break;
                        result = func_0DCCB0(D_00248E60[i], &list[i - first], (int)option->low, (int)option->high, context);
                    }
                    break;
                }
                case 7: {
                    unsigned int *list = func_0D4FE0(values * sizeof(unsigned int), 0, D_0016BED8, 0x289);
                    int i;

                    *(unsigned int **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_00248E60[i][strlen(D_00248E60[i]) - 1] == ':')
                            break;
                        result = func_0DCD28(D_00248E60[i], &list[i - first], func_13FF70(option->low), func_13FF70(option->high), context);
                    }
                    break;
                }
                case 8: {
                    float *list = func_0D4FE0(values * sizeof(float), 0, D_0016BED8, 0x29A);
                    int i;

                    *(float **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_00248E60[i][strlen(D_00248E60[i]) - 1] == ':')
                            break;
                        result = func_0DCDA8(D_00248E60[i], &list[i - first], context, option->low, option->high);
                    }
                    break;
                }
                case 9: {
                    void **list = func_0D4FE0(values * sizeof(void *), 0, D_0016BED8, 0x2AB);
                    int i;

                    *(void ***)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_00248E60[i][strlen(D_00248E60[i]) - 1] == ':')
                            break;
                        result = func_0DCF30(D_00248E60[i], &list[i - first], context);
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
        func_0DD160(options, count, next, end, context);
}
