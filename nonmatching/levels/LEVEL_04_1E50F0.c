/* USA Metalis and Dayni Moon, 212 bytes each. The pinned link differs
 * by two words in Metalis, first +0x64 at the second loop's cursor setup.
 * Dayni Moon has eight additional local data and call differences,
 * first +0x30. Reopen with a paired-cursor allocation control and
 * reviewed bindings for the current particle handle and destroy helper.
 */
typedef struct {
    unsigned char pad00[0x18];
    int *first[8];
    int *second[8];
    unsigned char pad58[0x34];
    unsigned char active;
} State;

struct Obj {
    unsigned char pad00[0x58];
    State *state;
};

extern int *D_0020F858;
extern void func_09A948(int *unit);

void func_1E50F0(struct Obj *obj)
{
    State *state = obj->state;
    unsigned int i;
    unsigned int j;
    int **unit = state->first;
    int **second;

    for (i = 0; i < 8; i++, unit++) {
        if (*unit != 0) {
            if (*unit == D_0020F858)
                D_0020F858 = 0;
            else
                func_09A948(*unit);
            *unit = 0;
        }
    }

    second = state->second;
    for (j = 0, unit = second; j < 8; j++, unit++) {
        if (*unit != 0) {
            if (*unit == D_0020F858)
                D_0020F858 = 0;
            else
                func_09A948(*unit);
            *unit = 0;
            second[j] = 0;
        }
    }
    state->active = 0;
}
