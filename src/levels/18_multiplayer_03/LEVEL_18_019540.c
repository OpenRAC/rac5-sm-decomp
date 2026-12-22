/* RAC5 role
 * Symbol: func_019540
 * Name: EvaluateCondition
 * Kind: inferred
 * Subsystem: Script / Conditions
 * Confidence: medium
 * Behavior: Evaluates one condition record: an operation number and its
 *   operands. The first argument is not read.
 * Evidence: Its case table has 11 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x019540; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x019540 */
extern int func_024458(int offset, unsigned char mask);
extern unsigned int func_024578(int index, unsigned int bit);
extern int func_021ED8(int category, int selector);
extern unsigned char func_024710(unsigned int index);
extern unsigned char func_024780(unsigned int index);
extern unsigned int func_024500(int index, unsigned int bit);
extern unsigned int func_000340(int index);
extern unsigned int func_025578(unsigned int first, unsigned int second);

unsigned int func_019540(void *context, int operation, unsigned int operand,
                         unsigned int parameter)
{
    unsigned int result = 0;

    switch (operation) {
    case 0:
        result = func_024458((int)operand, (unsigned char)parameter) != 0;
        break;
    case 1:
        result = func_024578((int)(operand * 2u + 2u),
                             (unsigned char)parameter) != 0;
        break;
    case 2:
        result = func_021ED8((int)operand, -1);
        break;
    case 3:
        if (operand != 0) {
            unsigned int (*callback)(void) = (unsigned int (*)(void))operand;
            return callback();
        }
        break;
    case 4:
        result = func_024710(operand);
        break;
    case 5:
        result = func_024780(operand);
        break;
    case 6:
        result = func_024500((int)operand, (unsigned char)parameter) != 0;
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
            return func_025578(operand, parameter);
        break;
    }
    return result;
}
