/* RAC5 role
 * Symbol: __cp_pop_exception
 * Name: __cp_pop_exception
 * Kind: recovered
 * Subsystem: Runtime / Exceptions
 * Confidence: high
 * Behavior: Drops one handler reference of a C++ exception record. When none is
 *   left and the record is not the current uncaught one, unlinks it from the
 *   exception list, runs its cleanup on the thrown value and frees the value
 *   and the record. Terminates the program when the record is not in the list.
 * Evidence: The boot symbol table names this address. __get_eh_info supplies
 *   the list head, __is_pointer__FPv decides whether the thrown value is
 *   freed, and __eh_free releases both blocks.
 * Scope: SCUS_976.15, BOOT 0x01E98220, one placement
 */

/* USA boot 0x01E98220, 196 bytes. Written from the retail code, like the
 * accepted level copies of this function.
 */
typedef struct cp_eh_info {
    void *match_function;
    short language;
    short version;
    void *value;
    void *type;
    void (*cleanup)(void *, int);
    int caught;
    struct cp_eh_info *next;
    int pad1C;
    long handlers;
    void *original_value;
} cp_eh_info;

extern cp_eh_info **__get_eh_info(void);
extern int __is_pointer__FPv(void *p);
extern void __eh_free(void *p);
extern void terminate__Fv(void) __attribute__((noreturn));

void __cp_pop_exception(cp_eh_info *p) {
    cp_eh_info **q = __get_eh_info();

    p->handlers--;
    if (p->handlers != 0) {
        return;
    }
    if (p == *q && p->caught == 0) {
        return;
    }
    for (; *q != 0 && *q != p; q = &(*q)->next) {
    }
    if (*q == 0) {
        terminate__Fv();
    }
    *q = p->next;
    if (p->cleanup != 0) {
        p->cleanup(p->value, 2);
    }
    if (!__is_pointer__FPv(p->type)) {
        __eh_free(p->original_value);
    }
    __eh_free(p);
}
