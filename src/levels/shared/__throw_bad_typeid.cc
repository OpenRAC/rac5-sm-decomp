/* RAC5 role
 * Symbol: __throw_bad_typeid
 * Name: __throw_bad_typeid
 * Kind: recovered
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Throws a bad_typeid object: allocates the exception object,
 *   copies a temporary into it, asks it for its type information and registers
 *   it with its destructor, then starts the throw. It never returns.
 * Evidence: The boot symbol table names the same body __throw_bad_typeid,
 *   directly behind __throw_bad_cast. The type function in the virtual table
 *   of the object refers to the class name 10bad_typeid. The compiler calls it
 *   when typeid gets a null pointer.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x0256C0, LEVEL_01.REL + 0x1EC938,
 *   LEVEL_02.REL + 0x2015D0 and 18 more placements of this source; 21 complete
 *   USA placements share this behavior
 */

/* FRONTEND.REL:0x0256C0 */
#pragma interface
class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const;
};

class bad_typeid : public exception {
public:
    bad_typeid() {}
    virtual ~bad_typeid() {}
};

extern "C" void __throw_bad_typeid(void)
{
    throw bad_typeid();
}
