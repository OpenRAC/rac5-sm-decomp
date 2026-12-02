/* USA LEVEL_01:0x0173A8. Applies mode 1 to the fixed categories and to category 17 for IDs 5 and 7.
   The representative code and 32-byte switch table link exactly in isolation.
   Revisit when the other 14 sites can resolve the game-state and category helpers. */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_1F3FAC;
extern int func_024EC8(int category, int selector);
extern int func_025120(unsigned int category, int mode, int selector, int apply);

void func_0173A8(void)
{
    func_025120(2, 1, -1, (unsigned char)(func_024EC8(2, -1) ^ 1));
    func_025120(4, 1, -1, (unsigned char)(func_024EC8(4, -1) ^ 1));
    func_025120(16, 1, -1, (unsigned char)(func_024EC8(16, -1) ^ 1));

    switch (D_1F3FAC->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_025120(17, 1, -1, (unsigned char)(func_024EC8(17, -1) ^ 1));
        break;
    case 7:
        func_025120(17, 1, -1, (unsigned char)(func_024EC8(17, -1) ^ 1));
        break;
    }
}
