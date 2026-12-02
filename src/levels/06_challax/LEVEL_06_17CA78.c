typedef void (*MovieCompletion)(void *context);

typedef struct {
    unsigned char reserved_00[0x70];
    float timer;
} Actor;

extern int func_026468(int bank, int id);
extern void func_024E28(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6);
extern void func_17CB08(void *context);

void func_17CA78(Actor *actor)
{
    if (actor->timer < 0.0f) {
        if (func_026468(6, 0x6950A9FB) != 1) {
            if (actor->timer <= -2.0f) {
                func_024E28(6, 1, func_17CB08, 0, actor, -1, 1);
            }
        }
    }
}
