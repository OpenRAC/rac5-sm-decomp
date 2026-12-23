/* RAC5 role
 * Symbol: func_01CFB8
 * Name: ReadLineOptions
 * Kind: descriptive
 * Subsystem: Configuration / Option parsing
 * Confidence: high
 * Behavior: Reads the option that starts at one word of a split
 *   configuration line. It looks the name up in the option table without
 *   regard to case, counts the words up to the next name that ends with a
 *   colon, and, when the option was not found before and enough words
 *   follow, converts them by the type of the option and marks it as found.
 *   Then it calls itself for the next option of the line. It returns
 *   nothing.
 * Evidence: D_00197860 holds the words of the line in rows of 512
 *   characters, func_01C9C0 cleans a name before strcasecmp, and
 *   func_01CB08, func_01CB80, func_01CC00, func_01CC80, func_01CD88 and
 *   func_01CE10 convert one value each. Types 6 to 9 allocate a list with
 *   func_01C870 and store its length in the option. The meaning of the
 *   context value is not known.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x01CFB8; 21 USA placements
 */

/* USA FRONTEND.REL:0x01CFB8, 1512 bytes, 21 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1512 bytes; 6 differing words by position, 6 after alignment; first difference
 * +0x158. No matching credit.
 * Remaining difference: one reload register: retail reads the value at sp+0x618 into $v1
 * and copies it to $a2, this source uses $a0 and loads the value twice. In retail the value
 * count was probably in a register of its own before it was stored. The count at sp+0x614
 * and the search index at sp+0x610 are stored and never loaded, as in retail.
 * Reopen with a statement that keeps the wanted value count in a register of its own.
 */
/* FRONTEND:0x01CFB8 -- reads the option at one word of a parsed configuration line: looks its name up in the option table, converts the words that follow it by the type of the option and goes on with the next option of the line. */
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

extern char D_00197860[][0x200];
extern char D_00109568[];

extern unsigned int strlen(const char *text);
extern int strcasecmp(const char *a, const char *b);
extern void func_01CA60(char *src, char *dst);
extern char *func_01C9C0(const char *src, char *dst);
extern void *func_01C870(int size, int zero, char *file, int line);
extern unsigned int func_0240A0(float value);
extern int func_01CB08(const char *text, int *value, int low, int high, int context);
extern int func_01CB80(const char *text, unsigned int *value, unsigned int low, unsigned int high, int context);
extern int func_01CC00(const char *text, float *value, int context, float low, float high);
extern int func_01CC80(const char *text, char *value, int context);
extern int func_01CD88(const char *text, void **value, int context);
extern int func_01CE10(const char *a, const char *b, const char *c, const char *d, Vec4 *value, int context, float low, float high);


void func_01CFB8(Option *options, int count, int first, int end, int context)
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

    func_01CA60(D_00197860[first], word);
    func_01C9C0(word, key);
    /* The result is still 0 here; retail loads it from its stack slot as the first index. */
    i = result;
    if (i < 0)
        i = 0;
    for (; i < count; i++) {
        func_01C9C0(options[i].name, name);
        if (strcasecmp(name, key) == 0)
            break;
    }
    index = i;
    first++;
    for (i = first; i < end; i++) {
        if (D_00197860[i][strlen(D_00197860[i]) - 1] == ':') {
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
                    result = func_01CB08(D_00197860[first], option->value, (int)option->low, (int)option->high, context);
                    break;
                case 1:
                    {
                        unsigned int *value = option->value;

                        result = func_01CB80(D_00197860[first], value, func_0240A0(option->low), func_0240A0(option->high), context);
                    }
                    break;
                case 2:
                    result = func_01CC00(D_00197860[first], option->value, context, option->low, option->high);
                    break;
                case 3:
                    result = func_01CC80(D_00197860[first], option->value, context);
                    break;
                case 4:
                    result = func_01CD88(D_00197860[first], option->value, context);
                    break;
                case 5:
                    result = func_01CE10(D_00197860[first], D_00197860[first + 1], D_00197860[first + 2], D_00197860[first + 3], option->value, context, option->low, option->high);
                    break;
                case 6: {
                    int *list = func_01C870(values * sizeof(int), 0, D_00109568, 0x278);
                    int i;

                    *(int **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_00197860[i][strlen(D_00197860[i]) - 1] == ':')
                            break;
                        result = func_01CB08(D_00197860[i], &list[i - first], (int)option->low, (int)option->high, context);
                    }
                    break;
                }
                case 7: {
                    unsigned int *list = func_01C870(values * sizeof(unsigned int), 0, D_00109568, 0x289);
                    int i;

                    *(unsigned int **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_00197860[i][strlen(D_00197860[i]) - 1] == ':')
                            break;
                        result = func_01CB80(D_00197860[i], &list[i - first], func_0240A0(option->low), func_0240A0(option->high), context);
                    }
                    break;
                }
                case 8: {
                    float *list = func_01C870(values * sizeof(float), 0, D_00109568, 0x29A);
                    int i;

                    *(float **)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_00197860[i][strlen(D_00197860[i]) - 1] == ':')
                            break;
                        result = func_01CC00(D_00197860[i], &list[i - first], context, option->low, option->high);
                    }
                    break;
                }
                case 9: {
                    void **list = func_01C870(values * sizeof(void *), 0, D_00109568, 0x2AB);
                    int i;

                    *(void ***)option->value = list;
                    option->count = values;
                    for (i = first; i < first + values; i++) {
                        if (D_00197860[i][strlen(D_00197860[i]) - 1] == ':')
                            break;
                        result = func_01CD88(D_00197860[i], &list[i - first], context);
                    }
                    break;
                }
                default:
                    result = 0;
                    break;
                }
                /* Changes nothing; retail stores the wanted count at sp+0x614 for this test and never loads it. */
                if (result == 0 && values > needed)
                    result = 0;
                if (result)
                    option->found = 1;
            }
        }
    }
    if (next != -1)
        func_01CFB8(options, count, next, end, context);
}
