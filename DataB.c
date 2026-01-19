#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <stdlib.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <locale.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include "DataB.h"


int index_search(int id, User bd[SIZE])
{
	int j = 0;
	while (j < SIZE)
	{
		if (bd[j].num == id) return j;
		j++;
	}
	return id;
}

User replacing_el(User user, int n)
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

int search_f(User bd[SIZE], int n)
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
			if (!strcmp(bd[j].peop.surname, us)) return j;
			j++;
		}
	}

	if (n == 3)
	{
		puts("Введите искомое имя: ");
		scanf("%s", &us);

		while (j < SIZE)
		{
			if (!strcmp(bd[j].peop.name, us)) return j;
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

	return bd;
}