/* RAC5 role
 * Symbol: func_130778
 * Name: LoadLevelFiles
 * Kind: descriptive
 * Subsystem: Loading / Level files
 * Confidence: medium
 * Behavior: Loads the data files of the current level. It builds two file
 *   names with the level number and loads the first file. When a buffer exists
 *   and the second file is smaller than 0x1A9000 bytes, it is loaded too.
 *   Returns 1, or 0 without a buffer. The name argument is not read.
 * Evidence: func_1072B0 is WAD_Load of the main executable, which repeats a
 *   load until it succeeds, and func_107468 returns the size of a file from
 *   its header. LEVEL_01:0x0198C8, the start of a level, passes the name of a
 *   level file and reports an error on 0.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x107898; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x107898 */
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_1072B0(char *buf, char *arg, int *out);
extern int GetBufferCachePtr__Fv(void);
extern unsigned int func_107468(char *buf);
extern int D_001D16A0;
extern char D_001CE0C8[];
extern char D_001CE0E0[];
extern char D_001B5B1C[];

int func_130778(const char *name)
{
    char buf1[0x20];
    char buf2[0x20];
    int x;
    int y;
    long h;

    sprintf(buf1, D_001CE0C8, D_001D16A0);
    sprintf(buf2, D_001CE0E0, D_001D16A0);
    h = func_1072B0(buf1, D_001B5B1C, 0);
    y = GetBufferCachePtr__Fv();
    if (y == 0)
        return 0;
    if (func_107468(buf2) < 0x1A9000) {
        func_1072B0(buf2, (char *)&x, &y);
        return h != 0;
    }
    return 1;
}
