/* RAC5 role
 * Symbol: __dynamic_cast
 * Name: __dynamic_cast
 * Kind: recovered
 * Subsystem: C++ runtime / Type information
 * Confidence: high
 * Behavior: Converts an object pointer to a related class at run time. It
 *   asks the type function of the source class for its descriptor and calls
 *   the conversion method of that descriptor with the target descriptor, the
 *   access flag, the object, and the descriptor and address of the part the
 *   pointer names. Returns the converted pointer, or zero.
 * Evidence: The name and the parameters are those of __dynamic_cast in the
 *   public GCC 2.95 runtime, which returns the pointer. FRONTEND:0x026F40, the
 *   test of a thrown type against a catch type, uses the result.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x143668, LEVEL_21.REL + 0x143668; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x143668 */
typedef int (*Fn0)(void);
typedef void *(*Fn1)(int, int, int, int, int, int);

void *__dynamic_cast(Fn0 param_1, Fn0 param_2, int param_3, int param_4,
                 Fn0 param_5, int param_6)
{
    int iVar3;
    char *p;
    int uVar4;
    int uVar5;

    iVar3 = param_1();
    p = *(char **)(iVar3 + 4);
    iVar3 += *(short *)(p + 0x10);
    p += 0x10;
    uVar4 = param_2();
    uVar5 = param_5();
    return (*(Fn1 *)(p + 4))(iVar3, uVar4, param_3, param_4, uVar5, param_6);
}
