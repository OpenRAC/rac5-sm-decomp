/* libgcc exception runtime (__sjpopnthrow): runs the pending cleanups, pops the current dynamic handler and throws again. */
typedef struct eh_context {
    void *handler_label;
    void **dynamic_handler_chain;
    void *info;
    void *table_index;
} eh_context;

extern eh_context *(*D_002099E8)(void);
extern void func_024208(void);
extern void func_1EB640(void) __attribute__((noreturn));

void func_1EB7B8(void)
{
    eh_context *eh = (*D_002099E8)();
    void ***dhc = &eh->dynamic_handler_chain;
    void (*func)(void *, int);
    void *arg;
    void ***cleanup;

    cleanup = (void ***)&(*dhc)[1];

    if (cleanup[0]) {
        double store[200];
        void **buf = (void **)store;
        buf[1] = 0;
        buf[0] = (*dhc);

        if (!__builtin_setjmp(&buf[2])) {
            *dhc = buf;
            while (cleanup[0]) {
                func = (void (*)(void *, int))cleanup[0][1];
                arg = (void *)cleanup[0][2];
                cleanup[0] = (void **)cleanup[0][0];
                (*func)(arg, 2);
            }
            *dhc = buf[0];
        } else {
            func_024208();
        }
    }

    *dhc = (void **)(*dhc)[0];
    func_1EB640();
}
