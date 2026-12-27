/* RAC5 role
 * Symbol: func_0C1B88
 * Name: PrepareMenuCommand
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: medium
 * Behavior: Requests two matrices and two small fields in a temporary buffer and marks
 *   command 0x15F6 active before refreshing the menu.
 * Evidence: func_0183A0 copies valid state. func_0C1AE8 follows the command and flag
 *   writes to D_001EA750. The command's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C28E8
 */
extern int func_0183A0(void *a0, void *a1, void *a2, void *a3);
extern void func_0C1AE8(void);

typedef struct {
    int command;
    unsigned char reserved[0xc8];
    unsigned char flag;
} GlobalState;

extern GlobalState D_001EA750;

void func_0C1B88(void)
{
    unsigned char buffer[0x90];
    func_0183A0(buffer, buffer + 0x40, buffer + 0x80, buffer + 0x82);
    D_001EA750.command = 0x15f6;
    D_001EA750.flag = 1;
    func_0C1AE8();
}
