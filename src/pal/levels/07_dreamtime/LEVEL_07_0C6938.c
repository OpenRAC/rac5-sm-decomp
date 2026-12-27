/* RAC5 role
 * Symbol: func_0C6938
 * Name: PrepareMenuCommand
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: medium
 * Behavior: Requests two matrices and two small fields in a temporary buffer and marks
 *   command 0x15F6 active before refreshing the menu.
 * Evidence: func_0196A0 copies valid state. func_0C6898 follows the command and flag
 *   writes to D_00214C50. The command's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0C7698
 */
extern int func_0196A0(void *a0, void *a1, void *a2, void *a3);
extern void func_0C6898(void);

typedef struct {
    int command;
    unsigned char reserved[0xc8];
    unsigned char flag;
} GlobalState;

extern GlobalState D_00214C50;

void func_0C6938(void)
{
    unsigned char buffer[0x90];
    func_0196A0(buffer, buffer + 0x40, buffer + 0x80, buffer + 0x82);
    D_00214C50.command = 0x15f6;
    D_00214C50.flag = 1;
    func_0C6898();
}
