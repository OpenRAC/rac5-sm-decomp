/* Evaluate the operation encoded by three words of a condition record.
 *
 * The pinned GNU EE route at -O2 -G0 reproduces the code and table at twenty
 * USA placements in isolated links with the reviewed local call addresses.
 * Integration needs public resolver controls for those bindings and corrected
 * return contracts for the forwarding wrappers and indexed flag query.
 */
extern int func_027408(int offset, unsigned char mask);
extern unsigned int func_027528(int index, unsigned int bit);
extern int func_024EC8(int category, int selector);
extern unsigned char func_027680(unsigned int index);
extern unsigned char func_0276F0(unsigned int index);
extern unsigned int func_0274B0(int index, unsigned int bit);
extern unsigned int func_000520(int index);
extern unsigned int func_0284A8(unsigned int first, unsigned int second);

unsigned int func_01B888(void *context, int operation, unsigned int operand,
                         unsigned int parameter)
{
    unsigned int result = 0;

    switch (operation) {
    case 0:
        result = func_027408((int)operand, (unsigned char)parameter) != 0;
        break;
    case 1:
        result = func_027528((int)(operand * 2u + 2u),
                             (unsigned char)parameter) != 0;
        break;
    case 2:
        result = func_024EC8((int)operand, -1);
        break;
    case 3:
        if (operand != 0) {
            unsigned int (*callback)(void) = (unsigned int (*)(void))operand;
            return callback();
        }
        break;
    case 4:
        result = func_027680(operand);
        break;
    case 5:
        result = func_0276F0(operand);
        break;
    case 6:
        result = func_0274B0((int)operand, (unsigned char)parameter) != 0;
        break;
    case 7:
        result = 0;
        break;
    case 8:
        if (operand != 0) {
            unsigned int (*callback)(unsigned int) =
                (unsigned int (*)(unsigned int))operand;
            return callback(parameter);
        }
        break;
    case 9:
        if (operand < 28)
            return func_000520((int)operand);
        break;
    case 10:
        if (operand != 0)
            return func_0284A8(operand, parameter);
        break;
    }
    return result;
}
