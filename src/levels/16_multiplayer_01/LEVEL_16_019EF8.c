/* RAC5 role
 * Symbol: func_019EF8
 * Name: EvaluateCondition
 * Kind: inferred
 * Subsystem: Script / Conditions
 * Confidence: medium
 * Behavior: Evaluates one condition record: an operation number and its
 *   operands. The first argument is not read.
 * Evidence: Its case table has 11 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x019EF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x019EF8 */
extern int func_024EA8(int offset, unsigned char mask);
extern unsigned int func_024FC8(int index, unsigned int bit);
extern int func_022890(int category, int selector);
extern unsigned char func_025160(unsigned int index);
extern unsigned char func_0251D0(unsigned int index);
extern unsigned int func_024F50(int index, unsigned int bit);
extern unsigned int func_000340(int index);
extern unsigned int func_025FC8(unsigned int first, unsigned int second);

unsigned int func_019EF8(void *context, int operation, unsigned int operand,
                         unsigned int parameter)
{
    unsigned int result = 0;

    switch (operation) {
    case 0:
        result = func_024EA8((int)operand, (unsigned char)parameter) != 0;
        break;
    case 1:
        result = func_024FC8((int)(operand * 2u + 2u),
                             (unsigned char)parameter) != 0;
        break;
    case 2:
        result = func_022890((int)operand, -1);
        break;
    case 3:
        if (operand != 0) {
            unsigned int (*callback)(void) = (unsigned int (*)(void))operand;
            return callback();
        }
        break;
    case 4:
        result = func_025160(operand);
        break;
    case 5:
        result = func_0251D0(operand);
        break;
    case 6:
        result = func_024F50((int)operand, (unsigned char)parameter) != 0;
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
            return func_000340((int)operand);
        break;
    case 10:
        if (operand != 0)
            return func_025FC8(operand, parameter);
        break;
    }
    return result;
}
