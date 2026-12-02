/* Allocates the kind-3 Giant Clank handler and registers its delta update. */
typedef struct {
    int reserved;
    int kind;
    void (*update)(void *context, int value);
} Handler;

extern char D_0016F170[];
extern void *func_0D4FE0(int size, int flags, char *file, int line);
extern void func_0F6018(void *context, int value);

Handler *func_0F6040(void)
{
    Handler *handler = func_0D4FE0(sizeof(Handler), 0, D_0016F170, 0x41D);

    handler->kind = 3;
    handler->update = func_0F6018;
    return handler;
}
