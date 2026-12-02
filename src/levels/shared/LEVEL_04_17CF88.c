/* USA EnemySawTorso class callback, 36 bytes.
 * Exact in Metalis. Dayni Moon differs only at the two calls under
 * address-name resolution, first at +0x08. Both placements link exactly
 * with their local callees. Reopen with the two reviewed call bindings.
 */
extern void func_1E5838(void);
extern void func_1F0A88(void);

void func_17CF88(void *class_record)
{
    func_1E5838();
    func_1F0A88();
}
