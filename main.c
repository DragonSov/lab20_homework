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
