/* RAC5 role
 * Symbol: __check_eh_spec
 * Name: __check_eh_spec
 * Kind: recovered
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Checks the active exception against the list of types that a
 *   function may throw. An allowed exception is thrown again. Otherwise it
 *   calls unexpected and catches what that throws: an allowed replacement is
 *   thrown again, a bad_exception object is thrown when the list allows that
 *   type, and in all other cases the program ends through terminate. It never
 *   returns.
 * Evidence: The boot symbol table names the same body __check_eh_spec. It
 *   reads the exception record through __get_eh_info and compares types with
 *   __throw_type_match_rtti. The operators new and delete call it with their
 *   exception specifications.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x025488, LEVEL_01.REL + 0x1EC700,
 *   LEVEL_02.REL + 0x201398 and 18 more placements of this source; 21 complete
 *   USA placements share this behavior
 */

/* FRONTEND.REL:0x025488 */
#pragma interface
class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const;
};

class bad_exception : public exception {
public:
    bad_exception() {}
    virtual ~bad_exception() {}
    virtual const char *what() const;
};

class type_info {
public:
    virtual ~type_info();
};

struct cp_eh_info {
    void *match_function;
    short language;
    short version;
    void *value;
    void *type;
    void (*cleanup)(void *, int);
    bool caught;
    cp_eh_info *next;
    long handlers;
    void *original_value;
};

extern "C" cp_eh_info **__get_eh_info(void);
extern "C" void *__throw_type_match_rtti(const void *catch_type, const void *throw_type, void *object);

void terminate() __attribute__((noreturn));
void unexpected() __attribute__((noreturn));

extern "C" void __check_eh_spec(int count, const void **spec)
{
    cp_eh_info *info = *__get_eh_info();

    for (int i = 0; i < count; ++i) {
        if (__throw_type_match_rtti(spec[i], info->type, info->value))
            throw;
    }

    try {
        unexpected();
    } catch (...) {
        if (info != (cp_eh_info *)__exception_info) {
            info = (cp_eh_info *)__exception_info;
            for (int i = 0; i < count; ++i) {
                if (__throw_type_match_rtti(spec[i], info->type, info->value))
                    throw;
            }
        }

        const type_info &bad = typeid(bad_exception);
        for (int i = 0; i < count; ++i) {
            if (__throw_type_match_rtti(spec[i], &bad, info->value))
                throw bad_exception();
        }

        terminate();
    }
}
