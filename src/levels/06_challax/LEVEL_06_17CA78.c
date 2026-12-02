typedef struct {
    unsigned char reserved_00[0x70];
    float timer;
} Actor;

extern int func_026468(int bank, int id);
extern void func_024E28(int bank, int state, int callback, int flags,
                        int context, int slot, int enabled);
extern void func_17CB08(void);

void func_17CA78(Actor *actor)
{
    if (actor->timer < 0.0f) {
        if (func_026468(6, 0x6950A9FB) != 1) {
            if (actor->timer <= -2.0f) {
                func_024E28(6, 1, (int)func_17CB08, 0, (int)actor, -1, 1);
            }
        }
    }
}
