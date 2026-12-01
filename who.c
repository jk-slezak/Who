#define _DEFAULT_SOURCE

#include <grp.h>
#include <pwd.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <utmpx.h>

#ifdef __APPLE__
typedef int group_id;
#else
typedef gid_t group_id;
#endif

#ifndef INITIAL_GROUPS_CAPACITY
#define INITIAL_GROUPS_CAPACITY 16
#endif

enum { MAX_GROUPS_CAPACITY = 65536 };

struct options {
  bool show_host;
  bool show_groups;
};

static bool parse_options(int argc, char *argv[], struct options *options) {
  int option;
  while ((option = getopt(argc, argv, "hg")) != -1) {
    switch (option) {
      case 'h':
        options->show_host = true;
        break;
      case 'g':
        options->show_groups = true;
        break;
      default:
        return false;
    }
  }
  return optind == argc;
}

static group_id *load_groups(const char *user, gid_t primary_group, int *count) {
  int capacity = INITIAL_GROUPS_CAPACITY;
  while (capacity <= MAX_GROUPS_CAPACITY) {
    group_id *groups = malloc((size_t)capacity * sizeof *groups);
    if (groups == NULL) {
      return NULL;
    }
    int found = capacity;
    if (getgrouplist(user, (group_id)primary_group, groups, &found) != -1) {
      *count = found;
      return groups;
    }
    free(groups);
    capacity = found > capacity ? found : capacity * 2;
  }
  return NULL;
}

static void report_user_error(const char *message, const char *user) {
  fflush(stdout);
  fprintf(stderr, "who: %s %s\n", message, user);
}

static void print_groups(const char *user) {
  struct passwd *account = getpwnam(user);
  if (account == NULL) {
    report_user_error("no passwd entry for", user);
    return;
  }

  int count = 0;
  group_id *groups = load_groups(user, account->pw_gid, &count);
  if (groups == NULL) {
    report_user_error("cannot read groups of", user);
    return;
  }

  for (int i = 0; i < count; i++) {
    gid_t gid = (gid_t)groups[i];
    struct group *group = getgrgid(gid);
    if (group != NULL) {
      printf("%s ", group->gr_name);
    } else {
      printf("%lu ", (unsigned long)gid);
    }
  }
  free(groups);
}

static void print_session(const struct utmpx *session, const struct options *options) {
  char user[sizeof session->ut_user + 1];
  snprintf(user, sizeof user, "%.*s", (int)sizeof session->ut_user, session->ut_user);
  printf("%s  ", user);

  if (options->show_host) {
    printf("%.*s  ", (int)sizeof session->ut_host, session->ut_host);
  }
  if (options->show_groups) {
    print_groups(user);
  }
  printf("\n");
}

int main(int argc, char *argv[]) {
  struct options options = {0};
  if (!parse_options(argc, argv, &options)) {
    fputs("usage: who [-h] [-g]\n", stderr);
    return EXIT_FAILURE;
  }

  setutxent();
  const struct utmpx *session;
  while ((session = getutxent()) != NULL) {
    if (session->ut_type == USER_PROCESS) {
      print_session(session, &options);
    }
  }
  endutxent();

  return EXIT_SUCCESS;
}
