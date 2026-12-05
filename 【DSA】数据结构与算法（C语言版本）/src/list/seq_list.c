#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t length;
    size_t capacity;
} SeqList;

bool ListReserve(SeqList *list, size_t capacity)
{
    if (capacity <= list->capacity) {
        return true;
    }
    if (capacity > SIZE_MAX / sizeof *list->data) {
        return false;
    }
    int *data = realloc(list->data, capacity * sizeof *list->data);
    if (data == NULL) {
        return false;
    }
    list->data = data;
    list->capacity = capacity;
    return true;
}

void ListDestroy(SeqList *list)
{
    free(list->data);
    *list = (SeqList){0};
}

bool ListInsert(SeqList *list, size_t i, int value)
{
    if (i == 0 || i - 1 > list->length || list->length == list->capacity) {
        return false;
    }
    size_t index = i - 1;
    for (size_t j = list->length; j > index; --j) {
        list->data[j] = list->data[j - 1];
    }
    list->data[index] = value;
    ++list->length;
    return true;
}

bool ListDelete(SeqList *list, size_t i, int *removed)
{
    if (i == 0 || i > list->length || removed == NULL) {
        return false;
    }
    *removed = list->data[i - 1];
    for (size_t j = i; j < list->length; ++j) {
        list->data[j - 1] = list->data[j];
    }
    --list->length;
    return true;
}

bool GetElem(const SeqList *list, size_t i, int *value)
{
    if (i == 0 || i > list->length || value == NULL) {
        return false;
    }
    *value = list->data[i - 1];
    return true;
}

size_t LocateElem(const SeqList *list, int value)
{
    for (size_t j = 0; j < list->length; ++j) {
        if (list->data[j] == value) {
            return j + 1;
        }
    }
    return 0;
}

int main(void)
{
    SeqList list = {0};
    int removed, value;
    if (!ListReserve(&list, 2) ||
        !ListInsert(&list, 1, 10) ||
        !ListInsert(&list, 2, 30) ||
        !ListReserve(&list, 4) ||
        !ListInsert(&list, 2, 20) ||
        !GetElem(&list, 2, &value) ||
        !ListDelete(&list, 3, &removed)) {
        ListDestroy(&list);
        return EXIT_FAILURE;
    }
    printf("position 2: %d\n", value);
    printf("removed: %d\n", removed);
    printf("position of 10: %zu\n", LocateElem(&list, 10));
    ListDestroy(&list);
    return EXIT_SUCCESS;
}
