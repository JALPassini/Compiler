%option noyywrap
%option yylineno

%{

int toupper(int c);

char nextLine[1] = "";
    int yycolno = 1, comment_block_start_line = 0, comment_block_start_col = 0;

char* remove_quotes(char* str) {
    char aux[strlen(str)];
        int i;
        for (i = 1; i < strlen(str) - 1; i++) {
            aux[i - 1] = str[i];
        }

        aux[strlen(str) - 2] = '\0';

        strcpy(str, aux);

        return str;
}
%}

%x COMMENT_BLOCK
%x COMMENT_LINE

%{
void toUpperCase(char* str) {
    int i;
    for (i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}
%}

%%
<INITIAL>
{
("\n"|"\r")                 {yycolno = 1; }
" "                         {yycolno += 1;}

void|int|char|return|break|switch|case|default|do|while|for|if|else|typedef|struct|printf|scanf|define|exit {
    toUpperCase(yytext);
    printf("%s%s",nextLine, yytext); nextLine[0] = '\n'; yycolno += yyleng; }

"+"                         { printf("%sPLUS", nextLine); nextLine[0] = '\n'; yycolno += yyleng; }
"-"                         { printf("%sMINUS", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"*"                         { printf("%sMULTIPLY", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"/"                         { printf("%sDIV", nextLine);}
"%"                         { printf("%sREMAINDER", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"++"                        { printf("%sINC", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"--"                        { printf("%sDEC", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"&"                         { printf("%sBITWISE_AND", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"|"                         { printf("%sBITWISE_OR", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"~"                         { printf("%sBITWISE_NOT", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"^"                         { printf("%sBITWISE_XOR", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"!"                         { printf("%sNOT", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"&&"                        { printf("%sLOGICAL_AND", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"||"                        { printf("%sLOGICAL_OR", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"=="                        { printf("%sEQUAL", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"!="                        { printf("%sNOT_EQUAL", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"<"                         { printf("%sLESS_THAN", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
">"                         { printf("%sGREATER_THAN", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"<="                        { printf("%sLESS_EQUAL", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
">="                        { printf("%sGREATER_EQUAL", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
">>"                        { printf("%sR_SHIFT", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"<<"                        { printf("%sL_SHIFT", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"="                         { printf("%sASSIGN", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"+="                        { printf("%sADD_ASSIGN", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"-="                        { printf("%sMINUS_ASSIGN", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
";"                         { printf("%sSEMICOLON", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
","                         { printf("%sCOMMA", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
":"                         { printf("%sCOLON", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"("                         { printf("%sL_PAREN", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
")"                         { printf("%sR_PAREN", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"{"                         { printf("%sL_CURLY_BRACKET", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"}"                         { printf("%sR_CURLY_BRACKET", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"["                         { printf("%sL_SQUARE_BRACKET", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"]"                         { printf("%sR_SQUARE_BRACKET", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"?"                         { printf("%sTERNARY_CONDITIONAL", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"#"                         { printf("%sNUMBER_SIGN", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }
"->"                        { printf("%sPOINTER", nextLine);nextLine[0] = '\n'; yycolno += yyleng; }


"0"[1-7]+             { printf("%sNUM_OCTAL(%s)",nextLine, yytext);nextLine[0] = '\n'; yycolno += yyleng; }
"0"(x|X)[0-9a-fA-F]+  { printf("%sNUM_HEXA(%s)",nextLine, yytext); nextLine[0] = '\n'; yycolno += yyleng;}
[0-9]+                { printf("%sNUM_INTEGER(%s)",nextLine, yytext);nextLine[0] = '\n'; yycolno += yyleng; }

\"(\\.|[^"\\])*\"     { 
    char* cleanedString = remove_quotes(yytext);
    printf("%sSTRING(%s)",nextLine, cleanedString); 
    nextLine[0] = '\n'; yycolno += yyleng;
}
'([^'\\\n]|\\.)'      {
    char* cleanedCharacter = remove_quotes(yytext);
    printf("%sCHARACTER(%s)",nextLine, cleanedCharacter); 
    nextLine[0] = '\n'; yycolno += yyleng;
}

[_a-zA-Z][_a-zA-Z0-9]* { if (yyleng > 255) {printf("%serror:lexical:%i:%i: identifier too long", nextLine, yylineno, yycolno);
                                            nextLine[0] = '\n'; yycolno += yyleng;} else printf("%sIDENTIFIER(%s)", nextLine, yytext);
                                                                                            nextLine[0] = '\n'; yycolno += yyleng; }

"/*"                  {BEGIN COMMENT_BLOCK; yycolno +=2; comment_block_start_line = yylineno;\
                       comment_block_start_col = yycolno - 2;}
"//"                  {BEGIN COMMENT_LINE; yycolno +=2;}

.                     {printf("%serror:lexical:%i:%i: %s", nextLine, yylineno, yycolno, yytext);}

}
<COMMENT_BLOCK>
{
    
"/"*"*/"                { BEGIN(INITIAL); yycolno += yyleng; }
"/*"                    { printf("%swarning:%i:%i: '/*' within block comment", nextLine, yylineno, yycolno); yycolno +=2; }
"\n"                    { yycolno = 1; }
<<EOF>>                 { printf("%serror:lexical:%i:%i: unterminated comment", nextLine, comment_block_start_line, comment_block_start_col); return 0; }
.                       { yycolno++; }

}

<COMMENT_LINE>
{

"\n"                    { yycolno = 1; BEGIN(INITIAL); }
.                       { yycolno++; }

}

%%

int main() {
    yylex();
    return 0;
}
