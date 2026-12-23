/* RAC5 role
 * Symbol: __builtin_vec_new
 * Name: __builtin_vec_new
 * Kind: recovered
 * Subsystem: C++ runtime / Memory
 * Confidence: high
 * Behavior: The C++ operator new for arrays. It passes the size to
 *   __builtin_new, the plain operator new, and returns the memory. An
 *   exception that leaves the call goes through the check of the exception
 *   specification, which allows only bad_alloc.
 * Evidence: The boot symbol table names the same body __builtin_vec_new. Its
 *   exception table covers the call with the check of a list that holds one
 *   type, bad_alloc.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1EB3F8, LEVEL_02.REL + 0x200090,
 *   LEVEL_03.REL + 0x203A88 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1EB3F8 */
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

extern "C" void *__builtin_new(unsigned int size) throw(bad_alloc);

extern "C" void *__builtin_vec_new(unsigned int size) throw(bad_alloc)
{
    return __builtin_new(size);
}
