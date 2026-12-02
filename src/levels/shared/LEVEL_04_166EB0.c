/* USA ClankRamTorso class callback, 36 bytes.
 * Exact in Metalis. Dayni Moon differs only at the two calls under
 * address-name resolution, first at +0x08. Both placements link exactly
 * with their local callees. Reopen with the two reviewed call bindings.
 */
extern void func_1F0A88(void);
extern void func_1E4710(void);

void func_166EB0(void *class_record)
{
    func_1F0A88();
    func_1E4710();
}
