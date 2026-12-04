struct Actor;
struct RenderWork;

extern int D_001BEF60;
extern float D_002E5410[64][3];
extern unsigned int D_002E5710;

typedef void (*RenderCallback)(struct RenderWork *, void *);

extern void func_155F48(struct RenderWork *work, void *context);
extern void func_08A508(RenderCallback draw, void *context, unsigned int flags, int index);
extern void func_070160(void *actor, float *out, int point);

void func_155E68(struct Actor *actor)
{
    unsigned int points;
    unsigned int player;

    if (D_001BEF60 == 0) {
        for (player = 0; player < 2; player++) {
            func_08A508(func_155F48, 0, D_002E5710, player);
        }
    } else if (D_001BEF60 >= 64) {
        return;
    }

    /* Keep the original 32-bit address calculation and single capacity check for the pair. */
    points = (unsigned int)D_002E5410 + (unsigned int)D_001BEF60 * 12;
    func_070160(actor, (float *)points, 15);
    D_001BEF60++;
    func_070160(actor, (float *)(points + 12), 16);
    D_001BEF60++;
}
