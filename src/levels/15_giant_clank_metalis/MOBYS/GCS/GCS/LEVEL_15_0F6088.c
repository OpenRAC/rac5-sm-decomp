/* Starts the Giant Clank prompt timer, queues the message and clears its flag. */
extern char D_002A8B58[];
extern char D_0016F188[];
extern unsigned char D_0015596C;
extern void func_094278(char *message, int code, unsigned int duration);

void func_0F6088(void)
{
    char *state = D_002A8B58;
    char *control = state + 0x40000;
    float *timer = (float *)(control + 0x4048);

    *timer = 150.0f;
    func_094278(D_0016F188, -119, 150);
    D_0015596C = 0;
}
