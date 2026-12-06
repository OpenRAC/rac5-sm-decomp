/* Record the pickup focus and prepare its draw packet. */
struct Focus;

extern unsigned int D_002AF2DC;
extern struct Focus *D_0021CB54;
extern int D_003ADF28;

void func_18FA78(struct Focus *focus)
{
    unsigned int word = (D_002AF2DC << 16) | 0xC0007044u;

    D_0021CB54 = focus;
    D_003ADF28 = (int)word;
}
