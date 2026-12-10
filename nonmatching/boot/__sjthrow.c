/* libgcc2.c (GNU CC 2.9, L_eh): run the pending cleanups, then jump to the next dynamic handler.
 * Retail: __sjthrow 0x01E97258..0x01E973D0 (376 bytes).
 * 9 December 2026: EXACT in an isolated compile (376/376 bytes, 94/94 words, only relocated fields masked) with sdk991111, -fexceptions, -O2 -G0 and GNU as; the same source matches at the 21 USA REL placements accepted in #451. Not yet gated in a complete-program link; the boot route needs qualification.
 */
typedef struct eh_context {
    void *handler_label;
    void **dynamic_handler_chain;
    void *info;
    void *table_index;
} eh_context;

extern eh_context *(*get_eh_context)(void);
extern void __terminate(void);

void __sjthrow(void)
{
    eh_context *eh = (*get_eh_context)();
    void ***dhc = &eh->dynamic_handler_chain;
    void *jmpbuf;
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
            __terminate();
        }
    }

    if (!eh->info || (*dhc)[0] == 0)
        __terminate();

    jmpbuf = &(*dhc)[2];
    *dhc = (void **)(*dhc)[0];
    __builtin_longjmp(jmpbuf, 1);
}
