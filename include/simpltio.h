#include <simplot.h>

void evaluate(/*unsigned*/ char *s);
void rs(/*unsigned*/ char *str);
void rv(float *v);
void level1(float *result);
void level2(float *result);
void level3(float *result);
void level4(float *result);
void level5(float *result);
void level6(float *result);
void primitive(float *result);
void arith(/*unsigned*/ char o, float *r , float *h);
void putback(void);
void gettoken(void);
int findslot(/*unsigned*/ char *s);
int isdelim(/*unsigned*/ char c);
int isin(/*unsigned*/ char c, /*unsigned*/ char *s);
int iswhite(/*unsigned*/ char c);
float findvar(/*unsigned*/ char *s);
#define LSTRING 13  /* maximum length for routine and file names = 12 */
#define DELIMITER 1
#define VARIABLE 2
#define NUMBER 3
#define MAXLENNAME 12
#define MAXNUMVAR 200


typedef /*unsigned*/ char string[LSTRING];
struct stringfloat{string name; float value; };
struct stringint{string name; int value; };

/*unsigned*/ char *prog;  /*expression to be analyzed */
/*unsigned*/ char token[80];
/*unsigned*/ char tok_type;



// $Id$
