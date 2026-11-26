#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK 4096

static int cat_stream(FILE *fp, const char *name) {
  char buf[CHUNK];
  size_t n;

  // Stream the file in fixed-size chunks: memory use stays constant no
  // matter how big the file is, and output starts immediately.
  // fread/fwrite are binary-safe (no problem with embedded '\0' bytes).

  while ((n = fread(buf, 1, sizeof(buf), fp)) > 0) {
    if (fwrite(buf, 1, n, stdout) != n) {
      fclose(fp);
      exit(1);
    }
  }

  if (ferror(fp)) {
    fprintf(stderr, "wcat: %s: %s\n", name, strerror(errno));
    return 1;
  }

  return 0;
}

int main(int argc, char **argv) {
  // No files given: read from stdin(terminal);
  if (argc < 2) {
    return cat_stream(stdin, "stdin");
  }

  // if file fails;
  int status = 0;

  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-") == 0) {
      if (cat_stream(stdin, "stdin") != 0) {
        status = 1;
      }
      continue;
    }

    FILE *fp = fopen(argv[i], "r");

    if (fp == NULL) {
      fprintf(stderr, "wcat: %s: %s\n", argv[i], strerror(errno));
      status = 1;
      continue;
    }

    if (cat_stream(fp, argv[i]) != 0) {
      status = 1;
    }
    fclose(fp);
  }

  return status;
}
