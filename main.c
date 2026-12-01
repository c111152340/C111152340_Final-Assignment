#define PDC_WIDE
#define PDC_FORCE_UTF8
#include <curses.h>

int main(void)
{
  initscr();
  endwin();

  return 0;
}