extern void *func_142468(void *, void *);
extern volatile long long *func_140840(unsigned short, void *, int); /* FAKEMATCH: nothing else writes this value; volatile only makes the compiler load all 64 bits before it takes the lower half; without it the code is 8 bytes shorter */

typedef struct Input {
    int initial;
    char pad_04[0x298];
    char status[1];
} Input;

void *func_140948(void *context, Input *input, void *key)
{
    char *entry = func_142468(context, key);
    unsigned short index;

    if (entry == 0)
        return 0;

    index = *(unsigned short *)(entry + 0x298);
    if (input->status[index] != 0)
        *(int *)entry = (int)*func_140840(index, input, 0);
    else
        *(int *)entry = input->initial;
    *(int *)entry += *(int *)(entry + 8);
    return entry;
}

/* RAC5 role
 * Symbol: func_140948
 * Name: next_stack_level
 * Kind: descriptive
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Moves the stack unwinder up by one frame. It reads the unwind
 *   description for the given code address into the supplied state and
 *   returns 0 when there is none. Otherwise the frame address of the caller
 *   comes from the register that the description names, when the current
 *   frame saved it, or from the current frame address. The stored offset is
 *   added, and the new state is returned.
 * Evidence: The body is that of next_stack_level in the public GCC 2.95
 *   runtime (libgcc2.c). func_142468 has the code of __frame_state_for and
 *   func_140840 that of get_reg_addr. The register number at 0x298 and the
 *   marks of saved registers at 0x29C fit the frame_state record of that
 *   runtime with 79 registers. The next function of the module, which
 *   carries out a throw, calls this one twice.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x140948 and LEVEL_21.REL + 0x140948;
 *   21 complete USA placements share this behavior
 */
