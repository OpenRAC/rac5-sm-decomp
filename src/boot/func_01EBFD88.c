extern int sceMcGetDir(int port, int slot, char *path, int mode, int max_entries,
                       int table_address);
extern int sceMcSync(int mode, int *command, int *result);

int func_01EBFD88(int port, int slot, char *path, int mode, int max_entries,
                  int table_address)
{
    int command;
    int result;

    sceMcGetDir(port, slot, path, mode, max_entries, table_address);
    sceMcSync(0, &command, &result);
    return result;
}
