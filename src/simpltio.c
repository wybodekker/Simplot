#include <simpltsy.h>
#include <string.h>
#include <simpltio.h>
#include <ctype.h>
#include <stdlib.h>
// _________rs__________
// Read string from file input;
// string may contain white space by enclosing it in ""'s.

void rs(char *str) {
   extern FILE *input,*logfile;
   char *s=str;
   do
      *str=fgetc(input); // get next non -white space character
   while (strchr(" \t\n",*str));
   if (*str=='"') {
      str--;
      do
         *(++str)=fgetc(input);
      while (*str!='"');
   } else {
      do
         *(++str)=fgetc(input);
      while (!strchr(" \t\n",*str));
   }
   *str=0;
   str=s;
   fprintf(logfile,"\"%s\"\t",s);
   while ((int)(s=strstr(str,"\\n"))) {
      *s++='\n';
      strcpy(s,s+1);
   }
}

// _________rv__________
// Read float from file input;
// value may be an expression

void rv(float *v) {
   extern FILE *input,*logfile;
   extern char *prog;
   char expression[80];
   extern char token[80];

   prog = expression;
try_again:
   fscanf(input,"%s",expression);
   if (*expression=='!') {
      fscanf(input,"%*[^\n]"); // skip rest of line if ! is found
      goto try_again;
   }
   gettoken();
   if (!*token) {
      P_err(31,"");
      return;
   }
   level1(v);
   fprintf(logfile,"%g\t",*v);
}
void evaluate( char *s) {
   extern FILE *logfile;
   extern char *prog;
   extern char token[80];
   float dummy;

   prog = s;
   gettoken();
   if (!*token) {
      P_err(31,"");
      return;
   }
   level1(&dummy);
   fprintf(logfile,"%g\t",dummy);
}

// __________ level1 __________
// process an assignment statement

void level1(float *result) {
   int slot,ttok_type;
   char temp_token[80];
   extern char tok_type;
   extern char token[80];
   extern struct stringfloat var[MAXNUMVAR];
   if (tok_type==VARIABLE) // save old token
   { strcpy(temp_token,token);
      ttok_type = tok_type;
      slot = findslot(token);
      gettoken();
      if (*token != '=') {
         putback();  // return current token
         strcpy(token,temp_token); // restore old token - not assignment
         tok_type = ttok_type;
      } else {
         gettoken(); // get next part of expression
         level2(result);
         var[slot].value = *result;
         return;
      }
   }
   level2(result);
}

// __________ findslot __________
// find index for name in var[].name
// if name does not exist, a new entry is created

int findslot( char *s) {
   int i=0;
   extern struct stringfloat var[MAXNUMVAR];
   while (*var[i].name) {
      if (!strcmp(var[i].name,s))
         return i;
      i++;
   }

   if (i<MAXNUMVAR) // create new variable
   { strcpy(var[i].name,s);
      var[i++].value = 0;
      *var[i].name='\0';  // replace empty-string marker
      return i-1;
   } else {
      P_err(32,"");
      exit(1);
   }
   return 0;
}

// __________ level2 __________
// add or subtract two terms

void level2(float *result) {
   float hold;
   register  char op;
   extern char token[80];

   level3(result);
   while((op = *token) == '+' || op == '-') {
      gettoken();
      level3(&hold);
      arith(op,result,&hold);
   }
}

// __________ level3 __________
// multiply or divide two factors

void level3(float *result) {
   float hold;
   register  char op;
   extern char token[80];

   level4(result);
   while((op = *token) == '*' || op == '/' || op == '%') {
      gettoken();
      level4(&hold);
      arith(op,result,&hold);
   }
}

// __________ level4 __________
// process integer exponent

void level4(float *result) {
   float hold;
   extern char token[80];

   level5(result);
   if (*token == '^') {
      gettoken();
      level4(&hold);
      arith('^',result,&hold);
   }
}

// __________ level5 __________
// unary + or -

void level5(float *result) {
   register  char op;
   extern char tok_type;
   extern char token[80];

   op = 0;
   if (((tok_type == DELIMITER ) && *token == '+') || *token == '-') {
      op = *token;
      gettoken();
   }
   level6(result);
   if (op=='-')
      *result = -(*result);
}

// __________ level6 __________
// process parenthesized expression

void level6(float *result) {
   extern char tok_type;
   extern char token[80];
   if ((*token == '(') && (tok_type == DELIMITER)) {
      gettoken();
      level1(result);
      if (*token != ')')
         P_err(30,"");
      gettoken();
   } else
      primitive(result);
}


// __________ primitive __________
// find value if number or variable

void primitive(float *result) {
   extern char token[80];
   extern char tok_type;
   switch(tok_type) {
      case VARIABLE:
         *result = findvar(token);
         gettoken();
         return;
      case NUMBER:
         *result = atof(token);
         gettoken();
         return;
      default:
         P_err(29,"");
   }
}

// __________ arith __________
// perform the specified arithmic

void arith( char o, float *r , float *h) {
   register int t,ex;
   switch(o) {
      case '-':
         *r -= *h;
         break;
      case '+':
         *r += *h;
         break;
      case '*':
         *r *= *h;
         break;
      case '/':
         *r /= *h;
         break;
      case '%':
         t = (*r)/(*h);
         *r -= t*(*h);
         break;
      case '^':
         ex = *r;
         if (*h==0) {
            *r = 1;
            break;
         }
         for (t = *h-1;t>0;--t)
            *r = (*r)*ex;
         break;
   }
}

// __________ putback __________
// return a token to its resting place

void putback() {
   extern char *prog;
   extern char token[80];
   char *t;
   t = token;
   for (;*t;t++)
      prog--;
}

// __________ findvar __________
// find the value of a variable

float findvar( char *s) {
   extern struct stringfloat var[MAXNUMVAR];
   if (!isalpha(*s)) {
      P_err(30,"");
      return 0;
   }
   return var[findslot(s)].value;
}

// __________ gettoken __________
// return token from the input string

void gettoken() {
   extern char *prog;
   register  char *temp;
   extern char token[80];
   extern char tok_type;

   tok_type = 0;
   temp = token;

   while (iswhite(*prog))
      ++prog;  // skip over white space

   if (isin(*prog,"+-*/%^=()")) {
      tok_type = DELIMITER;
      *temp++ = *prog++;
   } else if (isalpha(*prog)) {
      while (!isdelim(*prog)) {
         if (temp-token == MAXLENNAME) {
            P_err(33,"");
            exit(1);
         }
         *temp++ = *prog++;
      }
      tok_type = VARIABLE;
   } else if (isdigit(*prog) || *prog == '.') {
      while (!isdelim(*prog))
         *temp++ = *prog++;
      tok_type = NUMBER;
   }
   *temp = '\0';
}
// __________ iswhite __________
// return TRUE if space or tab

int iswhite( char c) {
   return ((c==' ' || c==9) ? 1 : 0);
}
// __________ isdelim __________
// return TRUE if delimiter ( +-* /^%() TAB SPACE NULL RETURN )

int isdelim( char c) {
   return ((isin(c," +-/*^%=()") || c=='\r' || c==9 || c==0) ? 1 : 0);
}
// __________ is_in __________
// return TRUE if character is in string

int isin( char c, char *s) {
   while (*s)
      if (*s++ == c)
         return 1;
   return 0;
}

// $Id$
