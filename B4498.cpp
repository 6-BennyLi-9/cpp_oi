#include <cstdio>
#include <cstdint>

int32_t n;
bool flg_x, flg_y;

int main() {
	scanf("%d", &n);

	for(int32_t i = 0; i < n; ++ i) {
		for(int32_t j = 0; j < n; ++ j) {
			flg_x = j == 0 || j == n - 1;
			flg_y = i == 0 || i == n - 1;

			if(flg_x && flg_y) {
				putchar('+');
			} else if (flg_x) {
				putchar('|');
			} else if (flg_y) {
				putchar('-');
			} else {
				putchar('*');
			}
		}

		puts("");
	}

	return 0;
}