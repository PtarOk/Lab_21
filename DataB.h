#ifndef HED
#define HED

#define SIZE 6

typedef struct child
{
	char name[25];
	char patronymic[30];
	char surname[30];
}Child; // структура имя/отче-во/фам-я

typedef struct user
{
	int num;
	Child peop;
} User; // Номер + ФИО

/*
Функция находит индекс элемента по id
@param bd - указательно на массив
@param id - номер элемента      

возвращяет индекс
*/
int index_search(int id, User bd[SIZE]);
/*
Функция меняет выбранный элемент массива (с консоли)
@param bd - указательно на массив
@param n - номер изменяемого элемента

возвращяет изменнёный элемент массива
*/
User replacing_el(User user, int n);
/*
Функция выполняет поиск введённого элемента
@param bd - указательно на массив
@param n - номер искомого элемента

возвращяет 0 при успешном поиске
*/
int search_f(User bd[SIZE], int n);
/*
Функция сортирует массив по выбранному элементу
@param bd - указательно на массив
@param n - кол-во элементов
@param pole - элемент структуры, по которому сортируется

возвращяет указатель на массив
*/
User* sort_select(User* bd, int n, int pole);
/*
Функция записывает массив в файл
@param bd - указатель на массив
@param n - кол-во элементов
@param filename - имя файла

возвращяет кол-во записанных элементов
*/
int output_file(char* filename, User* bd, int  n);
/*
Функция записывает данные из файла в массив
@param bd - указатель на массив
@param n - кол-во элементов
@param filename - имя файла

возвращяет указатель на массив
*/
User* input_file(char* filename, User* bd, int  n);



#endif 
