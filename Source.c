#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <stdlib.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <locale.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 6

/* 
Напишите программу, которая создает шаблон структуры с
двумя элементами в соответствии со следующими критериями:
a. Первый элемент - это номер социального страхования. Второй элемент
- это структура с тремя элементами. Его первый элемент содержит имя,
второй элемент - отчество, а последний элемент
- фамилию. Создайте и инициализируйте массив из пяти таких
структур. Попросите программу распечатать данные в этом формате:
Дриббл, Флосси М. -- 302039823
Печатается только начальная буква второго имени и
добавляется точка. Ни инициал (разумеется), ни точка не должны быть напечатаны, если
элемент второго имени не указан.
Напишите функцию, которая будет выполнять печать; передайте в
функцию структурный массив.
b. Измените часть a. передав структурное значение вместо
адреса.*/

typedef struct child
{
	char name[15];
	char patronymic[15];
	char surname[15];
}Child; // структура имя/отче-во/фам-я

typedef struct user
{
	int num;
	Child peop;
} User; // Номер + ФИО

int proverka(int i, User bd[SIZE]);
int put_peop_ptr(User* bd);
User proverka_2(User user, int n);
int proverka3(User bd[SIZE], int n);
User* sort_select(User* bd, int n, int pole);
//int input_file(char* filename, User* bd);
int output_file(char* filename, User* bd, int  n);
User* input_file(char* filename, User* bd, int  n);

int main() // вариант 1 (9%27+1)
{
	system("chcp 1251");
	setlocale(LC_ALL,"RUS");
	int in, vvodik;


	User bd[SIZE] = { 989, {"Владик", "Васильевич", "Кравченко"}, // инициализация 
					234, {"Иван", "Васильевич", "Попов"},
					456, {"Мария", "Алексеевна", "Льяко"},
					345, {"Дмитрий", "Антонович", "Смурыгин"},
					567, {"Миксим", "Игоревич", "Гонрностаев"},
					123, {"Юрий", "Александрович", "Дмитриенко"} };
	User* bd_ptr = &bd;
	while (1) {
		puts("\nВыбор действия:");
		puts("1. Вывести базу");
		puts("2. Изменить запись");
		puts("3. Поиск");
		puts("4. Сортировка");

		scanf("%d", &vvodik);

		switch (vvodik)
		{
		case 1:  put_peop_ptr(bd_ptr); continue;



		case 2:  puts("Пользователь, выберите запись, которую необходимо изменить (ввести номер):");
			     scanf("%d", &in);

				 int as = proverka(in, bd);
				 if (as == in) {
					 puts("Ошибка ввода/ нет такой записи");
					 continue;
				 }

				 printf("%d -- %s, %s %s\n", bd[as].num, bd[as].peop.surname, bd[as].peop.name, bd[as].peop.patronymic);

				 puts("Введите что желаете изменить: (1 - номер, 2 - Фамилия, 3 - Имя, 4 - Отчество)");
				 scanf("%d", &in);

				 proverka_2(bd[as], in);
				 continue;


		case 3: puts("Введите, по какому полю необходимо найти пользователя: (1 - номер, 2 - Фамилия, 3 - Имя, 4 - Отчество)");
				scanf("%d", &in);

				as = proverka3(bd, in);
				if(as) printf("%d -- %s, %s %s\n", bd[as].num, bd[as].peop.surname, bd[as].peop.name, bd[as].peop.patronymic); 
				else {
					puts("Ошибка ввода/ нет такой записи");
					continue;
				}
				continue;


		case 4: puts("Введите, по какому полю необходимо отсротировать пользователя: (1 - номер, 2 - Фамилия, 3 - Имя, 4 - Отчество)");
				scanf("%d", &in);
			    bd_ptr = sort_select(bd, SIZE, in);
				put_peop_ptr(bd);

				continue;

		case 5: puts("Массив структур записывает в файл...");
			char file_name[15] = "output_BD.txt";
				output_file(file_name, bd, 6);
				continue;

		case 6: puts("Массив структур записывает из файла...");
			char file_name_in[15] = "input_BD.txt";
			bd_ptr = input_file(file_name_in, bd, 9);
			continue;


		case 7: system("cls");
			continue;


		default: puts("Ошибка ввода"); continue;

		}
	}
	return 0;
}

int put_peop_ptr(User* bd) // передаю адрес массива
{
	int i = 0;
	while (i < SIZE) // до 6, т к инициализорованно 6 структур
	{
		if (bd[i].num != NULL) {
			printf("%d -- %s %s %s\n", bd[i].num, bd[i].peop.surname, bd[i].peop.name, bd[i].peop.patronymic);
		}
		i++;
	}
	return i;
}

int proverka(int i, User bd[SIZE])
{
	int j = 0;
	while (j < SIZE)
	{
		if (bd[j].num == i) return j;
		j++;
	}
	return i;
}

User proverka_2(User user, int n)
{
	char us[15];
	if (n == 1)
	{
		puts("Введите новый номер: ");
		scanf("%d", &n);
		user.num = n;
	}

	if (n == 2)
	{
		puts("Введите фамилию: ");
		scanf("%s", &us);

		strcpy(user.peop.surname, us);
	}

	if (n == 3)
	{
		puts("Введите имя: ");
		scanf("%s", &us);

		strcpy(user.peop.name, us);
	}
	
	if (n == 4)
	{
		puts("Введите отчество: ");
		scanf("%s", &us);

		strcpy(user.peop.patronymic, us);
	}

	return user;
}

int proverka3(User bd[SIZE], int n)
{	
	int j = 0, i;
	char us[15];
	if (n == 1)
	{
		puts("Введите искомый номер:");
		scanf("%d", &i);
		while (j < SIZE)
		{
			if (bd[j].num == i) return j;
			j++;
		}
	}

	if (n == 2)
	{
		puts("Введите искомую фамилию: ");
		scanf("%s", &us);

		while (j < SIZE)
		{
			if (!strcmp(bd[j].peop.surname,us)) return j;
			j++;
		}
	}

	if (n == 3)
	{
		puts("Введите искомое имя: ");
		scanf("%s", &us);

		while (j < SIZE)
		{
			if (!strcmp(bd[j].peop.name,us)) return j;
			j++;
		}
	}

	if (n == 4)
	{
		puts("Введите отчество: ");
		scanf("%s", &us);

		while (j < SIZE)
		{
			if (!strcmp(bd[j].peop.patronymic, us)) return j;
			j++;
		}
	}
	return 0;
}

User* sort_select(User* bd, int n, int pole)
{
	int imax;
	User temp;
	int j = 0;

	for (int i = 0; i < n - 1; i++)
	{
		imax = i;
		for (int j = i + 1; j < n; j++)
		{
			if (pole == 1 && bd[j].num < bd[imax].num) imax = j;
			if (pole == 4 && bd[j].peop.patronymic[0] < bd[imax].peop.patronymic[0]) imax = j;
			if (pole == 2 && bd[j].peop.surname[0] < bd[imax].peop.surname[0]) imax = j;
			if (pole == 3 && bd[j].peop.name[0] < bd[imax].peop.name[0]) imax = j;
		}
		temp = bd[i];
		bd[i] = bd[imax];
		bd[imax] = temp;
	}

	return bd;
}

int output_file(char* filename, User* bd, int  n)
{
	FILE* out;
	if ((out = fopen(filename, "w")) == NULL)
	{
		printf("Ошибка открытия файла для записи");
		return -1;
	}

	int i = 0;
	while (i < n) // до 6, т к инициализорованно 6 структур
	{
		if (bd[i].num != NULL || i == 0) {
			fprintf(out, "%.5d -- %.15s %.15s %.15s\n", bd[i].num, bd[i].peop.surname, bd[i].peop.name, bd[i].peop.patronymic);
		}
		i++;
	}
	fclose(out);

	return i;
}

User* input_file(char* filename, User* bd_d, int  n)
{
	FILE* out;
	User bd[15];
	if ((out = fopen(filename, "r")) == NULL)
	{
		printf("Ошибка открытия файла для записи");
		return -1;
	}

	int i = 0;
	while (i < n) 
	{
		if (bd[i].num != NULL || i == 0) {
			fscanf(out, "%d -- %s %s %s\n", &bd[i].num, &bd[i].peop.surname, &bd[i].peop.name, &bd[i].peop.patronymic);
		}
		i++;
	}
	fclose(out);
	put_peop_ptr(bd);
	return bd;
}
