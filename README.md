# Домашнее задание к работе 20
## Условие задачи
Считать текстовый файл winter.txt и выполнить над тестом
преобразование согласно варианту (полученный вариант текст записать
новый файл с именем, указанным пользователем):
Поменять местами первое и последнее слово в каждой строке

## 1. Алгоритм и блок-схема
## Алгоритм
1. Начало программы.
2. Объявление константы MAX_LINE = 1024 (максимальная длина строки).
3. Объявление переменных:
- FILE *in, *out — указатели на входной и выходной файлы;
- char input_name[100] = "winter.txt" — имя входного файла;
- char output_name[100] — имя выходного файла (вводится пользователем);
- char line[MAX_LINE] — буфер для чтения строк.
4. Ввод имени выходного файла с клавиатуры (scanf("%s", output_name)).
5. Открытие входного файла winter.txt на чтение (fopen(input_name, "rt")):
6. Открытие выходного файла на запись (fopen(output_name, "wt")):
7. Чтение входного файла построчно до конца файла (while (fgets(line, MAX_LINE, in))):
8. Поиск первого слова в строке, поиск последнего слова в строке, проверка количества слов:
9. Перестановка первого и последнего слова при записи в выходной файл:
10. Закрытие входного и выходного файлов (fclose(in), fclose(out)).
11. Вывод сообщения об успешном завершении и имени выходного файла.
12. Конец программы.
   
### Блок-схема

![Схема](./schema.png)

## 2. Реализация программы

```
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024

int main(void)
{
    setlocale(LC_ALL, "RUS");

    FILE* in, * out;
    char input_name[100] = "winter.txt";
    char output_name[100];
    char line[MAX_LINE];

    printf("Введите имя выходного файла: ");
    scanf("%s", output_name);

    in = fopen(input_name, "rt");
    if (in == NULL)
    {
        printf("Ошибка: не удалось открыть входной файл '%s'\n", input_name);
        return 1;
    }

    out = fopen(output_name, "wt");
    if (out == NULL)
    {
        printf("Ошибка: не удалось создать выходной файл '%s'\n", output_name);
        fclose(in);
        return 1;
    }

    while (fgets(line, MAX_LINE, in))
    {
        char* first_start = NULL;
        char* first_end = NULL;
        char* last_start = NULL;
        char* last_end = NULL;

        char* p = line;

        while (*p && isspace((unsigned char)*p))
            p++;

        if (*p)
        {
            first_start = p;
            while (*p && !isspace((unsigned char)*p))
                p++;
            first_end = p;
        }

        p = line + strlen(line) - 1;
        while (p >= line && isspace((unsigned char)*p))
            p--;

        if (p >= line)
        {
            last_end = p + 1;
            while (p >= line && !isspace((unsigned char)*p))
                p--;
            last_start = p + 1;
        }

        if (!first_start || !last_start || first_start == last_start)
        {
            fputs(line, out);
            continue;
        }

        fwrite(line, 1, first_start - line, out);
        fwrite(last_start, 1, last_end - last_start, out);
        fwrite(first_end, 1, last_start - first_end, out);
        fwrite(first_start, 1, first_end - first_start, out);
        fwrite(last_end, 1, strlen(line) - (last_end - line), out);
    }

    fclose(in);
    fclose(out);

    printf("Готово. Результат записан в файл: %s\n", output_name);
    return 0;
}
```


## 3. Результаты работы программы

![Схема](./result.png)