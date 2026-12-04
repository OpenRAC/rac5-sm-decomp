/*
 * Giant Clank kind-4 handler. Both links differ by ten words from +0x08.
 * Identify the indirect consumer to confirm whether it uses the prompt status.
 */
extern char D_002A8B58[];
extern const char D_0016F188[];
extern unsigned char D_0015596C;
extern void func_094278(const char *message, int code, unsigned int duration);

void func_0F6088(void)
{
    char *state = D_002A8B58;
    char *control = state + 0x40000;
    float *timer = (float *)(control + 0x4048);

    *timer = 150.0f;
    func_094278(D_0016F188, -119, 150);
    D_0015596C = 0;
}
