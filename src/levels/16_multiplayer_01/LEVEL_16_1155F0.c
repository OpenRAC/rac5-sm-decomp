/* LEVEL_16:0x1155F0 -- refreshes the two hint text lines when the selected entry changes and remembers the entry */
extern unsigned char D_001B8376;
extern int D_001B8378;
extern char D_001CF8F0[];
extern char D_001CF8F8[];
extern char D_001CF910[];
extern char D_002DF9F0[];

extern unsigned int func_112E38(void);
extern unsigned char func_115498(void);
extern int func_1161E0(int index);
extern void *func_1165C8(void *a0);
extern char *func_10F330(int key);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A7FD0(int index, char *name, int flag, int value);
extern unsigned int func_112E00(void);
extern char *func_115350(int index);
extern void func_0A8098(void *first, void *second, void *third);
extern void func_0A7F48(int index, int previous, int id);

/* Shows hint text id on one player's hint line after releasing the previous one. */
#define SHOW_HINT(index, previous, id) do { func_0A7F48((index), (int)(previous), (id)); } while (0)

void func_1155F0(int entry)
{
    int i;
    int value;
    void *record;

    if (D_001B8376 && entry == D_001B8378)
        return;
    if (func_112E38() && entry != 0)
        return;
    if (func_115498() == 0) {
        value = func_1161E0(entry);
        record = value ? func_1165C8((void *)value) : 0;
        sprintf(D_002DF9F0, func_10F330(0x675), record ? (char *)record : D_001CF8F0);
        for (i = 0; i < 2; i++)
            func_0A7FD0(i, D_002DF9F0, 0, 0x5A);
    } else if (func_112E00() == 1) {
        sprintf(D_002DF9F0, func_10F330(0x675), func_115350(entry));
        func_0A8098(D_002DF9F0, 0, (void *)0x5A);
    } else {
        for (i = 0; i < 2; i++) {
            if (entry)
                SHOW_HINT(i, D_001CF8F8, 0x671);
            else
                SHOW_HINT(i, D_001CF910, 0x670);
        }
    }
    D_001B8378 = entry;
    D_001B8376 = 1;
}
