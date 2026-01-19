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

/*
Функция выводит в консиль массив
@param bd - указательно на массив
возвращяет количество выведенных элементов массива
*/
int put_peop_ptr(User* bd);


int main() // вариант 1 (27%9+1)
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
		puts("5. Запись в файл");
		puts("6. Чтение из файла");

		scanf("%d", &vvodik);

		switch (vvodik)
		{
		case 1:  put_peop_ptr(bd_ptr); continue;



		case 2:  puts("Пользователь, выберите запись, которую необходимо изменить (ввести номер):");
			     scanf("%d", &in);

				 int as = index_search(in, bd);
				 if (as == in) {
					 puts("Ошибка ввода/ нет такой записи");
					 continue;
				 }

				 printf("%d -- %s, %s %s\n", bd[as].num, bd[as].peop.surname, bd[as].peop.name, bd[as].peop.patronymic);

				 puts("Введите что желаете изменить: (1 - номер, 2 - Фамилия, 3 - Имя, 4 - Отчество)");
				 scanf("%d", &in);

				 replacing_el(bd[as], in);
				 continue;


		case 3: puts("Введите, по какому полю необходимо найти пользователя: (1 - номер, 2 - Фамилия, 3 - Имя, 4 - Отчество)");
				scanf("%d", &in);

				as = search_f(bd, in);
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

		case 6: puts("Массив структур читает из файла...");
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


int put_peop_ptr(User* bd) 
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
