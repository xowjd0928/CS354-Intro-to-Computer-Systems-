#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void f(int pv1, int *pv2, int *pv3, int pv4[]) {
     int lv = pv1 + *pv2 + *pv3 + pv4[0];
pv1 =11;
*pv2 = 22;
*pv3 = 33;
pv4[0] = lv;
pv4[1] = 44; 
   }
void update(int *x) {
int *a;

*a = 16;

printf("%d", *a);
}
int main(void) {
char[] str = "string";
strcpy(str, "ss");
return 0; 
}

