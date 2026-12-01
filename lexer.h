#include <stddef.h>

#include "vector.h"

#define MEMORY_MAX 32767

typedef enum token_type {
  PLUS,
  MINUS,
  LEFT_SHIFT,
  RIGHT_SHIFT,
  LEFT_BRACKET,
  RIGHT_BRACKET,
  COMMA,
  DOT,
} TOKEN_TYPE;

const char *token_message[] = {
  "PLUS",
  "MINUS",
  "LEFT_SHIFT",
  "RIGHT_SHIFT",
  "LEFT_BRACKET",
  "RIGHT_BRACKET",
  "COMMA",
  "DOT"
};

typedef struct token {
  TOKEN_TYPE type;
  size_t position;
} token;

vector lex(const char *source)
{
  vector token_vec = new_vector(token);
  size_t length = strlen(source);
  for (size_t itr = 0; itr < length; itr++) {
    token token_symbol = {0};
    token_symbol.position = itr;
    switch(source[itr]) {
      case ('+'): {
        token_symbol.type = PLUS; break;
      };
      case ('-'): {
        token_symbol.type = MINUS; break;
      }
      case ('<'): {
        token_symbol.type = LEFT_SHIFT; break;
      }
      case ('>'): {
        token_symbol.type = RIGHT_SHIFT; break;
      }
      case ('['): {
        token_symbol.type = LEFT_BRACKET; break;
      }
      case (']'): {
        token_symbol.type = RIGHT_BRACKET; break;
      }
      case (','): {
        token_symbol.type = COMMA; break;
      }
      case ('.'): {
        token_symbol.type = DOT; break;
      }
      default: continue;
    }

    vector_push(&token_vec, &token_symbol);
  }
  return token_vec;
}

void token_to_message(vector *token_vec)
{
  for (size_t itr = 0; itr < token_vec->length; itr++) {
    token tok = *(token *)vector_at(token_vec, itr);
    fprintf(stderr, "%-16s %zu\n", token_message[tok.type], tok.position);
  }
}
