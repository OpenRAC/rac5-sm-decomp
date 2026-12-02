/*
 * USA Level 01: all 72 bytes reproduce with the default GCC profile.
 * The strict resolver first differs at +0x04 in other placements. Retry
 * after verifying each callback address and the second callee's contract.
 */

typedef void (*UpdateCallback)(void *);

extern int func_080C48(void *argument, UpdateCallback callback, unsigned int key);
extern void func_1B48C0(void *argument);
extern void func_1DBE68(void *argument, float step);

void func_1B4878(void *argument, float step)
{
    func_080C48(argument, func_1B48C0, 1);
    func_1DBE68(argument, step);
}
