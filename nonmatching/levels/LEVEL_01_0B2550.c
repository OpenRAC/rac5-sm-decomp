/*
 * USA LEVEL_01.REL candidate [0x0B2550, 0x0B25FC).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 128 / 172 bytes.
 * First differing word at +0x4.
 * Recover the pulse record layout and test the existing no-strength-
 * reduction flag against the measured index scaling. Review the excluded
 * sibling-like suffix before integration.
 */
struct Pulse {
    int remaining;
    int value;
    int fields[3];
};

extern struct Pulse D_00327988[4];

void func_0B2550(void)
{
    struct Pulse *pulse = D_00327988;
    unsigned int i;

    for (i = 0; i < 4; ++i, ++pulse) {
        if (pulse->remaining != 0)
            --pulse->remaining;
        if (pulse->remaining == 0)
            pulse->value -= 8;
        else
            pulse->value += 8;
        if (D_00327988[i].value > 255)
            D_00327988[i].value = 255;
        if (D_00327988[i].value < 0)
            D_00327988[i].value = 0;
    }
}
