#include <stdio.h>
#include <locale.h>
#include <wchar.h>

int main(void) {
    setlocale(LC_ALL, "");

    wprintf(L"Каркас проекта lab10 готов.\n");
    wprintf(L"Модули ещё не подключены.\n");

    return 0;
}
