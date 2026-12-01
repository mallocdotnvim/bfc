#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "lexer.h"

#define MEMORY_MAX 32767

char *read_file(char *filename)
{
  FILE *fpin = fopen(filename, "r");
  if (fpin == NULL) return NULL;

  fseek(fpin, 0, SEEK_END);
  long file_size = ftell(fpin);

  if (file_size < 0) return NULL;
  
  rewind(fpin);

  char *file_buffer = malloc(sizeof(char) * (file_size + 1));
  fread(file_buffer, 1, file_size / sizeof(char), fpin);
  file_buffer[file_size] = '\0';
  fclose(fpin);

  return file_buffer;
}

int main(int argc, char *argv[])
{
  uint8_t *memory; memory = malloc(sizeof(uint8_t) * MEMORY_MAX);

  char *buffer = read_file(argv[1]);

  vector lex_vec = lex(buffer);
  token_to_message(&lex_vec);
}