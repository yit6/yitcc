int add(int a, int b) {
	int sum;

	sum = a + b;

	return sum;
}

void do_lots() {
	int nums[20];

	for (int i = 0; i < 20; i++) {
		nums[i] = 0;
	}

	for (int i = 0; i < 20; i++) {
		for (int j = i+1; j < 20; j++) {
			nums[j]++;
		}
	}

	char a = 'a';
	char b = 'b';
	char c = a+b-'a';
	char bs0 = '\\';
	char bs1 = '\b';
}

void float_shit(double a, double b) {
	if (a-b > 100.0) {
		return;
	}

	a = a*b;
	b = a*a-b*b;

	a = 0.123;

	b *= a;

	if (0x123 == 0443) {
		a = a>b?a:b;
	}
}
