#include <stdio.h>
char* s = "#include <stdio.h>%cchar*s=%c%s%c;%cint main(){printf(s,10,34,s,34,10,10);return 0;}%c";
int main() { printf(s, 10, 34, s, 34, 10, 10);return 0; }

#include <stdio.h>
char* s = "#include <stdio.h>%cchar*s=%c%s%c;%cint main(){printf(s,10,34,s,34,10,10);return 0;}%c";
int main() { printf(s, 10, 34, s, 34, 10, 10);return 0; }

#include <cstdio>
char* s = "#include <cstdio>%cchar* s = %c%s%c;int main(){print}"