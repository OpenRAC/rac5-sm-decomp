extern int func_1ED8028(void *module, int length, const char *arguments, int *out);

int sceSifLoadModuleBuffer(void *a, int b, const char *c) {
    int out;
    return func_1ED8028(a, b, c, &out);
}
