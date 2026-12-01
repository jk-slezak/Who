#define main who_main
#include "../who.c"
#undef main

int main(int argc, char *argv[]) {
  if (argc > 1) {
    print_groups(argv[1]);
    return EXIT_SUCCESS;
  }

  struct passwd *current_account = getpwuid(getuid());
  if (current_account == NULL) {
    fputs("groups_test: no passwd entry for the current user\n", stderr);
    return EXIT_FAILURE;
  }
  print_groups(current_account->pw_name);
  return EXIT_SUCCESS;
}
