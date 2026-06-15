#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef enum TokenType {
  NUMBER,
  PLUS,
  MINUS,
  STAR,
  SLASH
} token_type_t;

typedef struct Token {
  token_type_t token_type;
  char *lexeme;
} token_t;

typedef struct TokenList {
  token_t *tokens;
  token_t *end_token;
  token_t *position;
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
      case '*':
        *next_token = (token_t){
          .token_type = STAR,
          .lexeme = "*"
        };
        next_token++;
        break;
      case '/':
        *next_token = (token_t){
          .token_type = SLASH,
          .lexeme = "/"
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
  token_list->position = tokens;
  return token_list;
}

typedef struct ParserTreeObject parser_tree_object_t;
parser_tree_object_t *term(token_list_t *token_list);
parser_tree_object_t *literal(token_list_t *token_list);
parser_tree_object_t *factor(token_list_t *token_list);

typedef struct Binary {
  token_t operator;
  parser_tree_object_t *left;
  parser_tree_object_t *right;
} binary_t;


typedef union ParserTreeObjectData {
  binary_t binary;
  token_t literal;
} parser_tree_object_data_t;

typedef enum ParserTreeObjectKind {
  BINARY,
  LITERAL
} parser_tree_object_kind_t;

typedef struct ParserTreeObject {
  parser_tree_object_data_t data;
  parser_tree_object_kind_t kind;
} parser_tree_object_t;

parser_tree_object_t *parser(token_list_t *token_list) {
  return term(token_list);
}

parser_tree_object_t *term(token_list_t *token_list) {
  parser_tree_object_t *object = factor(token_list); 
  while (token_list->position->token_type == PLUS || token_list->position->token_type == MINUS) {
    parser_tree_object_t *binary = malloc(sizeof(parser_tree_object_t));
    binary->data.binary.operator = *token_list->position;
    binary->data.binary.left = object;
    token_list->position++;
    binary->data.binary.right = factor(token_list);
    binary->kind = BINARY;
    object = binary;
  }
  return object;
}

parser_tree_object_t *factor(token_list_t *token_list) {
  parser_tree_object_t *object = literal(token_list);
  while (token_list->position->token_type == STAR || token_list->position->token_type == SLASH) {
    parser_tree_object_t *binary = malloc(sizeof(parser_tree_object_t));
    binary->data.binary.operator = *token_list->position;
    binary->data.binary.left = object;
    token_list->position++;
    binary->data.binary.right = literal(token_list);
    binary->kind = BINARY;
    object = binary;
  }
  return object;
}

parser_tree_object_t *literal(token_list_t *token_list) {
  parser_tree_object_t *literal = malloc(sizeof(parser_tree_object_t));
  literal->kind = LITERAL;
  literal->data.literal = *token_list->position;
  printf("parser: token %d lexeme: %s\n", token_list->position->token_type, token_list->position->lexeme);
  token_list->position++;
  return literal;
}

void print_ast(parser_tree_object_t *node, int indent) {
    if (node == NULL)
        return;

    if (indent >= 10) {
      return;
    }

    for (int i = 0; i < indent; i++)
        printf("  ");

    switch (node->kind) {
        case LITERAL:
            printf("%s\n", node->data.literal.lexeme);
            break;

        case BINARY:
            printf("(%s)\n", node->data.binary.operator.lexeme);

            print_ast(node->data.binary.left, indent + 1);
            print_ast(node->data.binary.right, indent + 1);
            break;
    }
}


parser_tree_object_t *interpreter(parser_tree_object_t *node) {
  switch (node->kind) {
    case LITERAL:
      return node;
    case BINARY:
      parser_tree_object_t *result = malloc(sizeof(parser_tree_object_t));
      result->kind = LITERAL;
      int left = atoi(interpreter(node->data.binary.left)->data.literal.lexeme);
      int right = atoi(interpreter(node->data.binary.right)->data.literal.lexeme);
      result->data.literal.lexeme = malloc(10);
      switch (node->data.binary.operator.token_type) {
        case PLUS:
          result->data.literal.token_type = PLUS;
          sprintf(result->data.literal.lexeme, "%d", left + right);
          break;
        case MINUS:
          sprintf(result->data.literal.lexeme, "%d", left - right);
          break;
        case STAR:
          sprintf(result->data.literal.lexeme, "%d", left * right);
          break;
        case SLASH:
          sprintf(result->data.literal.lexeme, "%d", left / right);
          break;
      }
      return result;
  }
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

  parser_tree_object_t *node = parser(token_list);
  print_ast(node, 0);
  printf("\n\n");
  parser_tree_object_t *intrepret = interpreter(node);
  print_ast(intrepret, 0);
  return 0;
}
