#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int grep_stream(FILE *fp, const char *word, const char *label, int show_name,
                int *matched) {
  char *line = NULL;
  ssize_t len;
  size_t cap = 0;
  int status = 0;

  while ((len = getline(&line, &cap, fp)) != -1) {
    if (strstr(line, word) == NULL) {
      continue;
    }

    *matched = 1;

    if (show_name) {
      printf("%s:", label);
    }

    if (fwrite(line, 1, (size_t)len, stdout) != (size_t)len) {
      fprintf(stderr, "wgrep: write error: %s\n", strerror(errno));
      free(line);
      exit(2);
    }

    if (line[len - 1] != '\n') {
      putchar('\n');
    }
  }

  if (ferror(fp)) {
    fprintf(stderr, "wgrep: %s: %s\n", label, strerror(errno));
    status = 1;
  }

  free(line);
  return status;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("wgrep: searchterm [file ...]\n");
    return 1;
  }
  const char *word = argv[1];
  int matched = 0;
  int had_error = 0;

  // if files are not provided;
  if (argc == 2) {
    had_error = grep_stream(stdin, word, "(standard input)", 0, &matched);
    return had_error ? 2 : (matched ? 0 : 1);
  }

  int show_name = (argc > 3);

  for (int i = 2; i < argc; i++) {
    if (strcmp(argv[i], "-") == 0) {
      if (grep_stream(stdin, word, "(standard input)", show_name, &matched)) {
        had_error = 1;
      }

      continue;
    }

    FILE *fp = fopen(argv[i], "r");

    if (fp == NULL) {
      fprintf(stderr, "wgrep: %s: %s\n", argv[i], strerror(errno));
      had_error = 1;
      continue;
    }

    if (grep_stream(fp, word, argv[i], show_name, &matched)) {
      had_error = 1;
    }

    fclose(fp);
  }
  return had_error ? 2 : (matched ? 0 : 1);
}
