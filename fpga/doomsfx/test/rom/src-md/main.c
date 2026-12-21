/* edsd - the 68000's start (16 Dec 2026): no Sega CD here, straight to the command loop in work RAM */
extern void do_main(void);
int main(void)
{
    do_main();                  /* never returns */
    return 0;
}
