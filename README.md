# Who

[![CI](https://github.com/jk-slezak/Who/actions/workflows/ci.yml/badge.svg)](https://github.com/jk-slezak/Who/actions/workflows/ci.yml)

My own implementation of the Unix `who` command in C. It reads the user accounting database (`utmpx`) and prints the users who are currently logged in, optionally with their remote host and group memberships.

## Build

Requires a C11 compiler and `make`. Works on Linux and macOS.

```sh
make          # builds ./who
make check    # builds sanitized test binaries and runs all checks
make clean
```

## Usage

```
who [-h] [-g]
```

| Option | Prints |
|---|---|
| *(none)* | the login name of every user session |
| `-h` | also the remote host the session came from (empty for local sessions) |
| `-g` | also every group the user belongs to |

Example:

```sh
$ ./who -h -g
alice  192.168.1.20  staff admin everyone
bob    staff everyone
```

Unknown options or extra arguments print usage information and exit with status 1.

## Implementation notes

- `utmpx` fields are fixed-size arrays that are not guaranteed to end with `\0`, so they are printed with explicit length limits.
- The group buffer grows until `getgrouplist` fits every group, so users in many groups are listed completely.
- A group ID without a name is printed as a number, and a user without a `passwd` entry is reported on stderr. Neither crashes the program.
- Error messages flush stdout first, so they stay next to the line they refer to when both streams are redirected together.

## Tests

`make check` builds with `-Wall -Wextra -Wpedantic -Werror` and runs [`tests/check.sh`](tests/check.sh). CI runs it on Linux and macOS.

- Smoke tests run on both the release binary and a binary built with AddressSanitizer and UndefinedBehaviorSanitizer. They check exit codes exactly: 0 on success, 1 on invalid usage.
- The group listing is tested directly through [`tests/groups_test.c`](tests/groups_test.c), because CI machines have no logged-in sessions. One build starts with a one-element buffer, which forces it to grow. Its output must match a build whose buffer fits every group at once.
- A user without a `passwd` entry must produce exactly one error line on stderr.

## License

[GPL-3.0](LICENSE)
