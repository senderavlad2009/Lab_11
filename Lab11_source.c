#define _USE_MATH_DEFINES
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#define N 10
#define M_PI 3.14159265358979323846
//максималная длина массива для дз (т.к. длина массива должна быть константой)
#define n_max 100


//фуекция расчета значения f(x) (из лабы 8)
double f(double x);

//фуекция заполнения массива длиной len_mas, от заданного x с шагом h
double add_v_mas(double *mas, double len_mas, double x, double h);

//функция поиска среднего арифметического элементов массива длиной len_mas
double sr_znach(double *mas, double len_mas);

//функция поиска накопленного значения положительных элементов массива
double sum_pozitive(double* mas, double len_mas);

//функция поиска накопленного значения отрицательных элементов массива
double sum_negative(double* mas, double len_mas);

//функция поиска количества положительных элементов массива
double kol_pozitive(double *mas, double len_mas);

//функция поиска количества отрицательных элементов массива
double kol_negative(double *mas, double len_mas);

int dz(int* mas, int len_mas);


int main() {
	setlocale(LC_ALL, "RUS");

	// выбор задания
	int choice;
	float A[N];
	float temp;

	//для поиска среднего арифметического элементов массива из зпдания 1 и  
	// x,h - начальное значение табуляции и шаг для задания 2
	double sum = 0, res, x, h;

	//массив для задания 3
	int MAS_zd3[n_max];

	do {
		printf("Введите номер задания (0 - завершение работы программы): ");
		scanf("%d", &choice);
		switch (choice) {
		case 1: {
			printf("\tЗадание 1. Вариант 7 - уменьшить на константу значение кажого элемента массива\n");
			printf("Введите значения элементов массива A:\n");
			for (int i = 0; i < N; i++) {
				printf("A[%d] = ", i);
				scanf("%f", &temp);
				A[i] = temp;
			}
			printf("На какое число уменьшить каждый элемент массива?\n");
			scanf("%lf", &x);
			printf("Индекс | Исходное значение     | Новое значение\n");
			for (int i = 0; i < N; i++) {
				printf("   %d   |     %.6f          | %.6f\n", i, A[i], A[i] - x);
			}

			//поиск среднего арифметичксого элементов массива A[N]
			for (int i = 0; i < N; i++) {
				sum = sum + A[i];
			}
			res = sum / (double)N;
			printf("Среднее арифметическое элементов массива равно %lf\n", res);
			printf("\nПродолжить? (1 - да, 0 - нет)\n");
			scanf("%d", &choice);
			break;
		}
		case 2: {
			//Задание 2
			printf("Задание 2 - запонение массива значениями функции из ЛР 8\n");
			printf("3 * pow(cos(1.04 * x * PI / 180.0), 2)\n");
			printf("Введите начальное значение x и шаг:\n");
			scanf("%lf %lf", &x, &h);
			double MAS_zd2[100];
			add_v_mas(MAS_zd2, 100, x, h);
			for (int i = 0; i < 100; i++) {
				printf("MAS_zd2[%d] = %lf\n", i, MAS_zd2[i]);
			}
			printf("Сумма (накопленное значение) положительных элементов равна: %lf\n", sum_pozitive(MAS_zd2, 100));
			printf("Сумма (накопленное значение) отрицательных элементов равна: %lf\n", sum_negative(MAS_zd2, 100));
			printf("Количество положительных элементов равно: %lf\n", kol_pozitive(MAS_zd2, 100));
			printf("Количество отрицательных элементов равно: %lf\n", kol_negative(MAS_zd2, 100));
			printf("Среднее арифметическое элементов равно: %lf\n", sr_znach(MAS_zd2, 100));
			printf("\nПродолжить? (1 - да, 0 - нет)\n");
			scanf("%d", &choice);
			break;
			} 
		case 3: {
			int x_curr;
			int n;
			printf("ДЗ - ВАРИАНТ 7 - КОЛИЧЕСТВО ЭЛЕМЕНТОВ МАССИВА, РАСПОЛОЖЕННЫХ ДО МИНИМАЛЬНОГО ЭЛЕМЕНТА\n");
			printf("Введите длину массива:\n");
			scanf("%d", &n);
			printf("Введите значения элементов массива:\n");
			for (int i = 0; i < n; i++) {
				printf("MAS_zd3[%d] = ", i);
				scanf("%d", &x_curr);
				MAS_zd3[i] = x_curr;
			}
			printf("Количество элементов, расположенных до минимального равно %d", dz(MAS_zd3, n));
			printf("\nПродолжить? (1 - да, 0 - нет)\n");
			scanf("%d", &choice);
			break;
		}
		case 0: {
			printf("Досвидания!\n");
			break;
		}
		}	
	} while (choice != 0);
	return 0;	
}

double f(double x) {
	return 3 * pow(cos(1.04 * x * M_PI / 180.0), 2);
}

double add_v_mas(double *mas, double len_mas, double x,  double h) {
	for (int i = 0; i < len_mas; i++, x += h) {
		mas[i] = f(x);
	}
}

double sr_znach(double *mas, double len_mas) {
	double sum = 0;
	double res;
	for (int i = 0; i < len_mas; i++) {
		sum += mas[i];
	}
	res = sum / len_mas;
	return res;
}

double sum_pozitive(double* mas, double len_mas) {
	double res = 0;
	for (int i = 0; i < len_mas; i++) {
		if (mas[i] >= 0) res += mas[i];
	}
	return res;
}

double sum_negative(double* mas, double len_mas) {
	double res = 0;
	for (int i = 0; i < len_mas; i++) {
		if (mas[i] < 0) res += mas[i];
	}
	return res;
}

double kol_pozitive(double* mas, double len_mas) {
	int res = 0;
	for (int i = 0; i < len_mas; i++) {
		if (mas[i] >= 0) res += 1;
	}
	return res;
}

double kol_negative(double* mas, double len_mas) {
	int res = 0;
	for (int i = 0; i < len_mas; i++) {
		if (mas[i] < 0) res += 1;
	}
	return res;
}

int dz(int *mas, int len_mas) {
	int res = 0;
	int min = mas[0];
	for (int i = 1; i < len_mas; i++) {
		if (mas[i] < min) min = mas[i];
	}

	for (int i = 0; i < len_mas; i++) {
		if (mas[i] == min) res = i;
	}

	return res;
}