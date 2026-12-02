/* Clear the linked object's field when the Crossbow is removed. */
typedef struct {
    char *object;
} CrossbowState;

typedef struct {
    char pad00[0x58];
    CrossbowState *state;
} Crossbow;

extern void func_06AE40(char *object, int value);

void func_162180(Crossbow *crossbow)
{
    func_06AE40(crossbow->state->object, 0);
}
