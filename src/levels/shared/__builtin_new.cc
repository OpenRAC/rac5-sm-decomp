/* RAC5 role
 * Symbol: __builtin_new
 * Name: __builtin_new
 * Kind: recovered
 * Subsystem: C++ runtime / Memory
 * Confidence: high
 * Behavior: The C++ operator new. It asks malloc for the given size, or for
 *   one byte when the size is zero. While that fails it calls the installed
 *   new handler and tries again; without a handler it throws bad_alloc. Any
 *   other exception that leaves the function goes through the check of its
 *   exception specification. Returns the memory.
 * Evidence: The boot symbol table names the same body __builtin_new. It
 *   reads __new_handler, builds an object with the virtual table of bad_alloc
 *   and registers it through __cp_push_exception.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1EDB70, LEVEL_02.REL + 0x202808,
 *   LEVEL_03.REL + 0x206200 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1EDB70 */
extern "C" void *malloc(unsigned int size);

class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const;
};

class bad_alloc : public exception {
public:
    virtual const char *what() const;
};

typedef void (*new_handler)();

extern new_handler __new_handler;

extern "C" void *__builtin_new(unsigned int size) throw(bad_alloc)
{
    void *block;

    if (size == 0)
        size = 1;
    block = malloc(size);
    while (block == 0) {
        new_handler handler = __new_handler;

        if (handler == 0)
            throw bad_alloc();
        handler();
        block = malloc(size);
    }
    return block;
}
