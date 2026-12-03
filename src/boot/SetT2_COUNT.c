/* Set the counter register of the boot timer. */
extern void SetT2(volatile unsigned int *reg, unsigned int value);

void SetT2_COUNT(unsigned int value) {
    SetT2((volatile unsigned int *)0xB0001000, value);
}
