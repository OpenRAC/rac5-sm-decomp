/* Record the pickup focus and prepare its draw packet. */
struct Focus;

extern unsigned int D_002E705C;
extern struct Focus *D_00250D0C;
extern int D_003E6C10;

void func_192000(struct Focus *focus)
{
    unsigned int word = (D_002E705C << 16) | 0xC0007044u;

    D_00250D0C = focus;
    D_003E6C10 = (int)word;
}
