/* Load the settings identifier on first use and test its T10K marker. */
extern signed char D_01EFE430[];
extern signed char *scf_read_system_identifier_01EC5B78(void);

int IsT10K(void) {
    if (D_01EFE430[0] == 0) {
        scf_read_system_identifier_01EC5B78();
    }
    return D_01EFE430[4] == 'T';
}
