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
 * Evidence: func_122D20 is WAD_Load of the main executable, which repeats a
 *   load until it succeeds, and func_122ED8 returns the size of a file from
 *   its header. LEVEL_01:0x0198C8, the start of a level, passes the name of a
 *   level file and reports an error on 0.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x123360; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x123360 */
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_122D20(char *buf, char *arg, int *out);
extern int GetBufferCachePtr__Fv(void);
extern unsigned int func_122ED8(char *buf);
extern int D_002043F0;
extern char D_00201BF8[];
extern char D_00201C10[];
extern char D_001F098C[];

int func_130778(const char *name)
{
    char buf1[0x20];
    char buf2[0x20];
    int x;
    int y;
    long h;

    sprintf(buf1, D_00201BF8, D_002043F0);
    sprintf(buf2, D_00201C10, D_002043F0);
    h = func_122D20(buf1, D_001F098C, 0);
    y = GetBufferCachePtr__Fv();
    if (y == 0)
        return 0;
    if (func_122ED8(buf2) < 0x1A9000) {
        func_122D20(buf2, (char *)&x, &y);
        return h != 0;
    }
    return 1;
}
