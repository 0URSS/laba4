#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>

struct node
{
    char inf[256];
    int prior;
    struct node *next;
};

struct node *head = NULL;
int dlinna = 0;

struct node *get_struct(void)
{
    struct node *p;

    p = (struct node *)malloc(sizeof(struct node));
    if (p == NULL)
    {
        printf("Ошибка при распределении памяти\n");
        exit(1);
    }

    printf("Введите название объекта: ");
    scanf("%255s", p->inf);

    printf("Введите приоритет объекта: ");
    scanf("%d", &p->prior);

    p->next = NULL;
    return p;
}

void spstore(void)
{
    struct node *p = get_struct();
    struct node **link = &head;

    while (*link != NULL && (*link)->prior <= p->prior)
        link = &(*link)->next;

    p->next = *link;
    *link = p;
    dlinna++;
}

void review(void)
{
    struct node *struc = head;
    int number = 1;

    if (head == NULL)
    {
        printf("Очередь пуста\n");
        return;
    }

    printf("Объектов в очереди: %d\n", dlinna);
    while (struc != NULL)
    {
        printf("%d) %s - приоритет %d\n", number, struc->inf, struc->prior);
        number++;
        struc = struc->next;
    }
}

void serve(void)
{
    struct node *struc = head;

    if (head == NULL)
    {
        printf("Очередь пуста, обслуживать нечего\n");
        return;
    }

    head = head->next;
    dlinna--;
    printf("Обслужен объект \"%s\" с приоритетом %d\n", struc->inf, struc->prior);
    free(struc);
}

static void insert_by_priority(struct node *node)
{
    if (node == NULL) return;

    node->next = NULL;

    if (head == NULL || node->prior < head->prior)
    {
        node->next = head;
        head = node;
        return;
    }

    struct node *prev = head;
    while (prev->next != NULL && prev->next->prior <= node->prior)
        prev = prev->next;

    node->next = prev->next;
    prev->next = node;
}

void change_prior(void)
{
    char name[256];
    int new_prior;

    if (head == NULL)
    {
        printf("Очередь пуста\n");
        return;
    }

    printf("Введите название объекта (всем таким объектам поменяем приоритет): ");
    if (scanf("%255s", name) != 1)
    {
        printf("Некорректный ввод\n");
        while (getchar() != '\n');
        return;
    }

    printf("Введите новый приоритет: ");
    if (scanf("%d", &new_prior) != 1)
    {
        printf("Некорректный ввод приоритета\n");
        while (getchar() != '\n');
        return;
    }

    struct node *current      = head;
    struct node *previous     = NULL;
    struct node *matched_head = NULL;
    struct node *matched_tail = NULL;
    int moved_count = 0;

    while (current != NULL)
    {
        struct node *next_node = current->next;

        if (strcmp(current->inf, name) == 0)
        {
            if (previous == NULL)
                head = next_node;
            else
                previous->next = next_node;

            current->prior = new_prior;
            current->next  = NULL;

            if (matched_tail == NULL)
                matched_head = matched_tail = current;
            else
            {
                matched_tail->next = current;
                matched_tail = current;
            }

            moved_count++;
        }
        else
        {
            previous = current;
        }

        current = next_node;
    }

    while (matched_head != NULL)
    {
        struct node *p = matched_head;
        matched_head = matched_head->next;
        p->next = NULL;
        insert_by_priority(p);
    }

    if (moved_count == 0)
        printf("Объекты с названием \"%s\" не найдены\n", name);
    else if (moved_count == 1)
        printf("Изменён приоритет у 1 объекта \"%s\"\n", name);
    else
        printf("Изменён приоритет у %d объектов \"%s\"\n", moved_count, name);
}

void clear_list(void)
{
    struct node *struc;

    while (head != NULL)
    {
        struc = head;
        head = head->next;
        free(struc);
    }
    dlinna = 0;
}

int main(void)
{
    int choice;

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    do
    {
        printf("\n--- Приоритетная очередь ---\n");
        printf("1 - добавить объект\n");
        printf("2 - просмотреть очередь\n");
        printf("3 - обслужить первый объект\n");
        printf("4 - изменить приоритет у всех объектов с заданным именем\n");
        printf("0 - выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Нужно вводить номер пункта меню\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
        case 1: spstore();     break;
        case 2: review();      break;
        case 3: serve();       break;
        case 4: change_prior(); break;
        case 0: clear_list(); printf("Память освобождена\n"); break;
        default: printf("Такого пункта меню нет\n");
        }
    } while (choice != 0);

    return 0;
}