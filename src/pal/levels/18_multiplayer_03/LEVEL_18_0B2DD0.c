/* RAC5 role
 * Symbol: func_0B2DD0
 * Name: PrepareMenuCommand
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: medium
 * Behavior: Requests two matrices and two small fields in a temporary buffer and marks
 *   command 0x15F6 active before refreshing the menu.
 * Evidence: func_018F38 copies valid state. func_0C4838 follows the command and flag
 *   writes to D_00200950. The command's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B3AC8
 */
extern int func_016B90(void *a0, void *a1, void *a2, void *a3);
extern void func_0B2CC8(void);

typedef struct {
    int command;
    unsigned char reserved[0xc8];
    unsigned char flag;
} GlobalState;

extern GlobalState D_001AFE48;

void func_0B2DD0(void)
{
    unsigned char buffer[0x90];
    func_016B90(buffer, buffer + 0x40, buffer + 0x80, buffer + 0x82);
    D_001AFE48.command = 0x15f6;
    D_001AFE48.flag = 1;
    func_0B2CC8();
}
