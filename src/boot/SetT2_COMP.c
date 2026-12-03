/* Set the compare register of the boot timer. */
extern void SetT2(volatile unsigned int *reg, unsigned int value);

void SetT2_COMP(unsigned int value) {
    SetT2((volatile unsigned int *)0xB0001020, value);
}
