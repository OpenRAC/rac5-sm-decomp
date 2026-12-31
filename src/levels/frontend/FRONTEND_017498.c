/* RAC5 role
 * Symbol: func_017498
 * Name: ResetPageAndSelectModeOne
 * Kind: descriptive
 * Subsystem: Frontend / Menus
 * Confidence: high
 * Behavior: Resets the incoming page before selecting mode one.
 * Evidence: The first call forwards the page to func_022938, as in
 *   FRONTEND_017C68. The second sets the argument of func_0209E0 to one.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x017498, one USA placement
 */
struct Obj;
extern void func_022938(struct Obj *page);
extern void func_0209E0(int mode);

void func_017498(struct Obj *page)
{
    func_022938(page);
    func_0209E0(1);
}
