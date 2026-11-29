/* USA SCUS_976.15 boot next_stack_level, 0x01E97868..0x01E978F4.
 * Adapted from the accepted LEVEL_01_1EBC50.c with the measured boot call targets.
 */
extern void *func_1E99388(void *, void *);
extern volatile long long *func_1E97760(unsigned short, void *, int);

typedef struct Input {
    int initial;
    char pad_04[0x298];
    char status[1];
} Input;

void *func_1E97868(void *context, Input *input, void *key)
{
    char *entry = func_1E99388(context, key);
    unsigned short index;

    if (entry == 0)
        return 0;

    index = *(unsigned short *)(entry + 0x298);
    if (input->status[index] != 0)
        *(int *)entry = (int)*func_1E97760(index, input, 0);
    else
        *(int *)entry = input->initial;
    *(int *)entry += *(int *)(entry + 8);
    return entry;
}
