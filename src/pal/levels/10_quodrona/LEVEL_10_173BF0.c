/* RAC5 role
 * Symbol: func_173BF0
 * Name: ConfigureRiderDisplay
 * Kind: inferred
 * Subsystem: Vehicle / Player attachment
 * Confidence: medium
 * Behavior: Selects mode two for both settings, submits the owner's value and sets the
 *   remaining parameters to 100, 71, 75 and 75.
 * Evidence: func_0B8518 takes the variable value. UpdateRiddenActor calls this setup. The
 *   two final setters both receive 75, but their separate display roles are uncertain.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x174F40
 */
void func_0B8670(int a, int b);
void func_0B8518(int v);
void func_0B8550(int v);
void func_0B84B0(int v);
void func_0B85D8(int v);
void func_0B8430(int v);

struct Obj {
    unsigned char pad00[0xF0];
    int wF0;
};

void func_173BF0(struct Obj *o)
{
    func_0B8670(2, 2);
    func_0B8518(o->wF0);
    func_0B8550(100);
    func_0B84B0(71);
    func_0B85D8(75);
    func_0B8430(75);
}
