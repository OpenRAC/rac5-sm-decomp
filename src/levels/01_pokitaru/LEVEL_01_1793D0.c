/* Record the pickup focus and prepare its draw packet. */
struct Focus;

extern unsigned int D_00297DDC;
extern struct Focus *D_002079E4;
extern int D_00395EC8;

void func_1793D0(struct Focus *focus)
{
    unsigned int word = (D_00297DDC << 16) | 0xC0007044u;

    D_002079E4 = focus;
    D_00395EC8 = (int)word;
}
