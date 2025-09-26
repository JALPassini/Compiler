%{
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <stdbool.h>
    extern int yylex();
    extern char *yytext;
    void yyerror(char const *s);
    extern unsigned lineCounter;
    extern unsigned columnCounter;
    extern char *lineError;
    extern bool hasSyntaxError;
%}

%token VOID
%token INT
%token CHAR
%token RETURN
%token BREAK
%token SWITCH
%token CASE
%token DEFAULT
%token DO
%token WHILE
%token FOR
%token IF
%token ELSE
%token TYPEDEF
%token STRUCT
%token PLUS
%token MINUS
%token MULTIPLY
%token DIV
%token REMAINDER
%token INC
%token DEC
%token BITWISE_AND
%token BITWISE_OR
%token BITWISE_NOT
%token BITWISE_XOR
%token NOT
%token LOGICAL_AND
%token LOGICAL_OR
%token EQUAL
%token NOT_EQUAL
%token LESS_THAN
%token GREATER_THAN
%token LESS_EQUAL
%token GREATER_EQUAL
%token R_SHIFT
%token L_SHIFT
%token ASSIGN
%token ADD_ASSIGN
%token MINUS_ASSIGN
%token SEMICOLON
%token COMMA
%token COLON
%token L_PAREN
%token R_PAREN
%token L_CURLY_BRACKET
%token R_CURLY_BRACKET
%token L_SQUARE_BRACKET
%token R_SQUARE_BRACKET
%token TERNARY_CONDITIONAL
%token NUMBER_SIGN
%token POINTER
%token PRINTF
%token SCANF
%token DEFINE
%token EXIT
%token IDENTIFIER
%token NUM_INTEGER
%token NUM_OCTAL
%token NUM_HEXA
%token STRING
%token CHARACTER
%token EOL
%token EOP

%start S

%%

S: program EOP{
    printf("SUCCESSFUL COMPILATION.");
    exit(1);
}
;
program: declare program       {}
        | fuction program      {}
        |                      {}
;
declare: NUMBER_SIGN DEFINE IDENTIFIER expression    {}
           | declaretion_variable                    {}
           | declaretion_prototype                   {}
;
fuction: tipo loop_pointer IDENTIFIER parameters L_CURLY_BRACKET loop_variable command R_CURLY_BRACKET {}
;
declaretion_variable: tipo declaretion_variable_prime SEMICOLON {}
;
declaretion_variable_prime: loop_pointer IDENTIFIER loop_vetor opc_atribuicao declaretion_variable_double_prime {}
;
declaretion_variable_double_prime: COMMA declaretion_variable_prime {}
                                 |                                  {}
;
declaretion_prototype: tipo loop_pointer IDENTIFIER parameters SEMICOLON {}
;
parameters: L_PAREN opc_param R_PAREN {}
;
parameters_prime: tipo loop_pointer IDENTIFIER opc_atribuicao parameters_double_prime {}
;
parameters_double_prime: COMMA parameters_prime {}
                       |                        {}
;
opc_param: parameters_prime {}
         |                  {}
;
tipo: INT       {}
    | CHAR      {}
    | VOID      {}
;
block: L_CURLY_BRACKET command R_CURLY_BRACKET {}
;
command: lista_command command_prime {}
;
command_prime: command   {}
              |          {}
;
lista_command: DO block WHILE L_PAREN expression R_PAREN SEMICOLON                                                               {}
              | IF L_PAREN expression R_PAREN block lista_command_if                                                             {}
              | WHILE L_PAREN expression R_PAREN block                                                                           {}
              | FOR L_PAREN lista_command_exp SEMICOLON lista_command_exp SEMICOLON lista_command_exp R_PAREN block              {}
              | PRINTF L_PAREN STRING lista_command_print R_PAREN SEMICOLON                                                      {}
              | SCANF L_PAREN STRING COMMA BITWISE_AND IDENTIFIER R_PAREN SEMICOLON                                              {}
              | EXIT L_PAREN expression R_PAREN SEMICOLON                                                                        {}
              | RETURN lista_command_exp SEMICOLON                                                                               {}
              | expression SEMICOLON                                                                                             {}
              | SEMICOLON                                                                                                        {}
              | block                                                                                                            {}
;
lista_command_if: ELSE block {}
                 |           {}
;
lista_command_exp: expression {}
                  |           {}
;
lista_command_print: COMMA expression {}
                    |                 {}
;
expression: expression_atribuicao expression_prime {}
;
expression_prime: COMMA expression {}
               |                   {}
;
expression_atribuicao: expression_condicional                                             {}
                    | expression_unaria expression_atribuicao_prime expression_atribuicao {}
;
expression_atribuicao_prime: ASSIGN      {}
                          | ADD_ASSIGN   {}
                          | MINUS_ASSIGN {}
;
expression_condicional: expression_or_logico {}
                     | expression_or_logico TERNARY_CONDITIONAL expression COLON expression_condicional
;
expression_or_logico: expression_and_logico                                {}
                   | expression_or_logico LOGICAL_OR expression_and_logico {}
;
expression_and_logico: expression_or                                  {}
                    | expression_and_logico LOGICAL_AND expression_or {}
;
expression_or: expression_xor                         {}
            | expression_or BITWISE_OR expression_xor {}
;
expression_xor: expression_and                           {}
             | expression_xor BITWISE_XOR expression_and {}
;
expression_and: expression_igualdade                           {}
             | expression_and BITWISE_AND expression_igualdade {}
;
expression_igualdade: expression_relacional                               {}
                   | expression_igualdade EQUAL expression_relacional     {}
                   | expression_igualdade NOT_EQUAL expression_relacional {}
;
expression_relacional: expression_shift                                    {}
                    | expression_relacional LESS_THAN expression_shift     {}
                    | expression_relacional LESS_EQUAL expression_shift    {}
                    | expression_relacional GREATER_THAN expression_shift  {}
                    | expression_relacional GREATER_EQUAL expression_shift {}
;
expression_shift: expression_aditiva                         {}
               | expression_shift L_SHIFT expression_aditiva {}
               | expression_shift R_SHIFT expression_aditiva {}
;
expression_aditiva: expression_multiplicativa                         {}
                 | expression_aditiva PLUS expression_multiplicativa  {}
                 | expression_aditiva MINUS expression_multiplicativa {}
;
expression_multiplicativa: expression_cast                                    {}
                        | expression_multiplicativa MULTIPLY expression_cast  {}
                        | expression_multiplicativa DIV expression_cast       {}
                        | expression_multiplicativa REMAINDER expression_cast {}
;
expression_cast: expression_unaria                                {}
              | L_PAREN tipo loop_pointer R_PAREN expression_cast {}
;
expression_unaria: expression_pos_fixa        {}
                | INC expression_unaria       {}
                | DEC expression_unaria       {}
                | BITWISE_AND expression_cast {}
                | MULTIPLY expression_cast    {}
                | PLUS expression_cast        {}
                | MINUS expression_cast       {}
                | BITWISE_NOT expression_cast {}
                | NOT expression_cast         {}
;
expression_pos_fixa: expression_primaria {}
                  | expression_pos_fixa expression_pos_fixa_prime {}
;
expression_pos_fixa_prime: L_SQUARE_BRACKET expression R_SQUARE_BRACKET {}
                        | INC {}
                        | DEC {}
                        | L_PAREN expression_pos_fixa_double_prime R_PAREN {}
;
expression_pos_fixa_double_prime: expression_atribuicao l_expression_pos_fixa {}
                               |                                              {}
;
l_expression_pos_fixa: COMMA expression_atribuicao l_expression_pos_fixa {}
                    |                                                    {}
;
expression_primaria: IDENTIFIER                {}
                  | numero                     {}
                  | CHARACTER                  {}
                  | STRING                     {}
                  | L_PAREN expression R_PAREN {}
;
numero: NUM_INTEGER {}
      | NUM_HEXA    {}
      | NUM_OCTAL   {}
;
loop_pointer: MULTIPLY loop_pointer   {}
             |                        {}
;
loop_variable: declaretion_variable loop_variable {}
             |                                    {}
;
loop_vetor: L_SQUARE_BRACKET expression R_SQUARE_BRACKET loop_vetor {}
             |                                                      {}
;
opc_atribuicao: ASSIGN expression_atribuicao {}
              |                              {}
;
%%

void yyerror(char const *s) {
    hasSyntaxError = true;
    unsigned columnNumber = columnCounter - strlen(yytext);
    unsigned lineNumber = lineCounter;
    char strToken[8];
    int token;
    strcpy(strToken, yytext);
    if(yytext[0] != '\n' && yytext[0] != '\0') {
        while(true) {
            token = yylex();

            if(token == EOL || token == EOP) {
                break;
            }
        }  //Avança até a quebra de linha para pegar a linha completa onde ocorreu o erro
    }
    if(yytext[0] != '\0') {
        printf("error:syntax:%u:%u: %s\n", lineNumber, columnNumber, strToken);
    }else {
        printf("error:syntax:%u:%u: expected declaration or statement at end of input\n", lineNumber, columnNumber);
    }
    printf("%s\n", lineError);
    for(int i = 0; i < columnNumber - 1; i++) {
        printf(" ");
    }
    printf("^");
    exit(1);
}

int main() {
    fseek(stdin, 0, SEEK_END);
    int fSize = ftell(stdin);
    rewind(stdin);

    lineError = (char *) calloc(fSize, sizeof(char));

    yyparse();

    return 0;
}