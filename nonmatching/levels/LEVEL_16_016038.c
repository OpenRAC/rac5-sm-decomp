/* USA LEVEL_16.REL:0x016038, 672-byte level initialization candidate.
 * The isolated pinned link emits 660 bytes with 161 differing words,
 * beginning at entry. The cache import is displaced from its retail site.
 * Review the final loader call's incoming argument and level-specific
 * callee and data bindings before comparing the shared form again.
 */
typedef struct WadFile WadFile;
typedef struct WadHeader WadHeader;

extern WadFile *func_1072E8(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern WadFile *func_106D00(unsigned int signature, int type, void *cache);
extern void func_107190(void *first, void *second);
extern WadFile *func_1072A8(int type);
extern int func_107510(WadFile *file);
extern void func_082978(void);
extern void func_088FB8(void);
extern void func_088FF0(int slots, int bytes, int stride);
extern void func_0872E8(void);
extern void func_087300(int size);
extern void func_08E930(void);
extern void func_08E958(int slots, int size);
extern void func_0319D8(void);
extern void func_031A20(int amount);
extern void func_113060(void);
extern void func_113020(void);
extern int func_025100(unsigned int index);
extern int func_107608(void);
extern void func_016830(void);
extern void func_016000(void);
extern void func_070058(void);
extern float func_015A38(int level);
extern void func_012AD8(float step);
extern void func_017440(void);
extern void func_032450(void);
extern void func_0288F0(void);
extern void func_0701B0(void);
extern int func_108030(WadFile *file, int mode);
extern WadFile *func_106CB8(int type, WadHeader *cache);
extern char *func_106C80(char *file);
extern void func_0021B8(void);
extern void func_107600(void);
extern void func_017470(void);

extern unsigned int D_0019AE58;
extern void *D_0019AE5C;
extern int D_001D04A0;
extern unsigned int D_0019AD30;
extern unsigned int D_001DE7F0[8];
extern unsigned char D_001A419C;
extern int D_0019AD2C;
extern WadHeader *D_001B499C;
extern int D_001DE810[];
extern unsigned char D_0019AD34;

void func_016038(void *context)
{
    WadFile *first = func_1072E8(0xAA32989Du, 4);
    WadFile *second = func_106D00(0xAA32989Eu, 4, GetBufferCachePtr__Fv());
    WadFile *file;
    unsigned int i;
    int count;

    if (first != 0 && second != 0) {
        unsigned int *payload = (unsigned int *)((char *)first + 0xC0);

        func_107190(payload, (char *)second + 0xC0);
        D_0019AE58 = payload[1] & 0xFFFFFF;
        D_0019AE5C = payload + 2;
    } else {
        D_0019AE58 = 0;
        D_0019AE5C = 0;
    }

    D_0019AD30 = 0xFFFFFFFFu;
    for (i = 0; i < 8; i++)
        D_001DE7F0[i] = 0xFFFFFFFFu;

    func_107510(func_1072A8(2));
    func_082978();
    func_088FB8();
    func_088FF0(0x200, 0x100000, 0x10000);
    func_0872E8();
    func_087300(0x40000);
    func_08E930();

    if (D_001D04A0 == 8)
        func_08E958(0x27, 0x1000);
    else if (D_001D04A0 == 10)
        func_08E958(0x35, 0x1000);
    else
        func_08E958(0x40, 0x1000);

    func_0319D8();
    func_031A20(0x200);
    func_113060();
    func_113020();
    func_025100(D_001D04A0);
    if (func_107608()) {
        func_016830();
        func_016000();
        D_001A419C = 1;
        func_070058();
        func_012AD8(func_015A38(D_001D04A0));
        func_017440();
        func_032450();
        func_0288F0();
        func_0701B0();
        D_001A419C = 0;
    }

    file = func_1072A8(0);
    if (file != 0)
        D_0019AD2C = func_108030(file, 1);
    else
        D_0019AD2C = -1;

    file = func_106CB8(1, D_001B499C);
    count = 0;
    if (file != 0) {
        int *handles = D_001DE810;
        do {
            *handles++ = func_108030(file, 1);
            ++count;
            file = (WadFile *)func_106C80((char *)file);
        } while (file != 0);
    }
    D_0019AD34 = count;
    func_0021B8();
    func_107600();
    func_017470();
}
