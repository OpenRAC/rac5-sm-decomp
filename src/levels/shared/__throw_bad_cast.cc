/* RAC5 role
 * Symbol: __throw_bad_cast
 * Name: __throw_bad_cast
 * Kind: recovered
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Throws a bad_cast object: allocates the exception object, copies
 *   a temporary into it, asks it for its type information and registers it
 *   with its destructor, then starts the throw. It never returns.
 * Evidence: The boot symbol table names the same body __throw_bad_cast. The
 *   type function in the virtual table of the object refers to the class name
 *   8bad_cast. The compiler calls it when a dynamic cast to a reference type
 *   fails.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x025640, LEVEL_01.REL + 0x1EC8B8,
 *   LEVEL_02.REL + 0x201550 and 18 more placements of this source; 21 complete
 *   USA placements share this behavior
 */

/* FRONTEND.REL:0x025640 */
#pragma interface
class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const;
};

class bad_cast : public exception {
public:
    bad_cast() {}
    virtual ~bad_cast() {}
};

extern "C" void __throw_bad_cast(void)
{
    throw bad_cast();
}
