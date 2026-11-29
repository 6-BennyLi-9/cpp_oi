#include <cstdio>
#include <cstdint>
#include <stdlib.h>
#include <cstring>

char c1[5], c2[5];
char s1[5], s2[5];

int main()
{
    // freopen("travel.in", "r", stdin);
    // freopen("travel.out", "w", stdout);

    scanf("%s%s%s%s", c1, s1, c2, s2);
    int16_t x = s1[2] == 'F' ? 4 : s1[2] - 'A';
    int16_t y = s2[2] == 'F' ? 4 : s2[2] - 'A';
    bool a = !strcmp(c1, c2);
    bool b = a && s1[0] == s2[0] && s1[1] == s2[1];
    bool c = b && (x < 3) == (y < 3);
    bool d = c && abs(x - y) == 1;

    printf("%d%d%d%d", a, b, c, d);

    // fclose(stdin);
    // fclose(stdout);
    return 0;
}