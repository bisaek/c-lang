#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef enum TokenType {
  NUMBER,
  PLUS,
  MINUS
} token_type_t;

typedef struct Token {
  token_type_t token_type;
  char *lexeme;
} token_t;

typedef struct TokenList {
  token_t *tokens;
  token_t *end_token;
} token_list_t;

token_list_t *lexer(char *file_path) {
  FILE *file = fopen(file_path, "r");

  token_t *tokens = malloc(1000 * sizeof(token_t));
  token_t *next_token = tokens;

  char c;
  while ((c = fgetc(file)) != EOF) {
    switch (c) {
      case '+':
        *next_token = (token_t){
          .token_type = PLUS,
          .lexeme = "+"
        };
        next_token++;
        break;
      case '-':
        *next_token = (token_t){
          .token_type = MINUS,
          .lexeme = "-"
        };
        next_token++;
        break;
      default:
        if (isdigit(c)) {
          char *lexeme = malloc(10);
          char *next_lexeme_char = lexeme;
          do {
            *next_lexeme_char = c;
            next_lexeme_char++;
            c = fgetc(file);
          } while(isdigit(c));
          ungetc(c, file);
          *next_lexeme_char = '\0';
          *next_token = (token_t){
            .token_type = NUMBER,
            .lexeme = lexeme
          };
          next_token++;
        }
        break;
      
    }

  }

  //for (token_t *print_token = tokens; print_token < next_token; print_token++) {
  //  printf("token: %d lexeme: %s\n", print_token->token_type, print_token->lexeme);     
  //}
  token_list_t *token_list = malloc(sizeof(token_list_t));
  token_list->tokens = tokens;
  token_list->end_token = next_token - 1;
  return token_list;
}

int main(int argc, char **argv) {
  if(argc != 2) {
    printf("its should have a file as a argument");
    return 1;
  };

  token_list_t *token_list = lexer(argv[1]);
  for (token_t *print_token = token_list->tokens; print_token <= token_list->end_token; print_token++) {
    printf("token %d lexeme: %s\n", print_token->token_type, print_token->lexeme);
  }
  return 0;
}
