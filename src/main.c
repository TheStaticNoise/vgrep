#ifndef __unix 
#error "Unix systems only are supported"
#endif

#include <regex.h> // for future regex
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <unistd.h>
#include <fcntl.h>

// flags
// -h : help
// -v : version
// -p : pattern
// -i : use stdin

typedef enum flags {
  flag_help = 1 << 1, 
  flag_version = 1 << 2,
  flag_pattern = 1 << 3,
  flag_stdin = 1 << 4,
  flag_badin = 1 << 5
} flags;

int main(int argc, char** argv) {
  int16_t bitmask = 0;
  size_t params = 0;
  for (size_t i = 1; i < argc; i++) {
    size_t len = strlen(argv[i]);
    if (len == 0) continue;
    if (argv[i][0] != '-') params++;
  }
  printf("total params: %lu, total flags: %lu\n", params, argc-(1 + params));
  if (params == 0) {
    bitmask |= flag_stdin;
    // here we call directly the parsing bypassing the later process
    return 0;
  }
  char** ptr = malloc(params * sizeof(char*));
  if (!ptr) {fprintf(stderr, "Bad alloc of size: %lu", params * sizeof(char*)); return -1;}
  int8_t collect_patern = 0;
  for (size_t i = 1; i < argc; i++) {
    size_t len = strlen(argv[i]);
    if (len == 0) continue;
    if (collect_patern) 
    if (argv[i][0] == '-') {
      for (size_t r = 1; r < len; r++) {
        switch (argv[i][r]) {
          case 'h':
            bitmask |= flag_help;
            break;
          case 'i':
            bitmask |= flag_stdin;
            break;
          case 'v': 
            bitmask |= flag_version;
            break;
          case 'p':
            collect_patern = 1;
            break;
          default:
            bitmask |= flag_badin;
            break;
        }
        if (bitmask & flag_badin) break;
      }
      if (bitmask & flag_badin) break;
    }
  }
  if (bitmask & flag_badin) {
    fprintf(stderr, "Bad argument(s)!\n");
    return -1;
  }
  free(ptr);
  return 0;
}
