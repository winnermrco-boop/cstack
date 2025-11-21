#include "cstack.h"
#include <stdlib.h>
#include <string.h>

struct node {
    struct node* prev;
    unsigned int size;
    char data[0];
};

struct stack_entry {
    int reserved;
    struct node* stack;
    unsigned int size;
};

struct stack_entries_table {
    unsigned int size;
    struct stack_entry* entries;
};

static struct stack_entries_table g_table = {0u, NULL};

hstack_t stack_new(void) {
    // Инициализация глобальной таблицы при первом вызове
    if (g_table.entries == NULL) {
        g_table.size = 10;
        g_table.entries = (struct stack_entry*)calloc(g_table.size, sizeof(struct stack_entry));
        if (g_table.entries == NULL) {
            return -1;
        }
    }

    // Поиск свободного слота
    for (unsigned int i = 0; i < g_table.size; i++) {
        if (g_table.entries[i].reserved == 0) {
            g_table.entries[i].reserved = 1;
            g_table.entries[i].stack = NULL;
            g_table.entries[i].size = 0;
            return (hstack_t)i;
        }
    }

    // Увеличиваем таблицу, если нет свободных слотов
    unsigned int new_size = g_table.size * 2;
    struct stack_entry* new_entries = (struct stack_entry*)realloc(g_table.entries, 
                                                                  new_size * sizeof(struct stack_entry));
    if (new_entries == NULL) {
        return -1;
    }

    // Инициализируем новые слоты
    for (unsigned int i = g_table.size; i < new_size; i++) {
        new_entries[i].reserved = 0;
        new_entries[i].stack = NULL;
        new_entries[i].size = 0;
    }
////////////////////////////
    g_table.entries = new_entries;
    g_table.entries[g_table.size].reserved = 1;
    hstack_t new_handler = (hstack_t)g_table.size;
    g_table.size = new_size;
    
    return new_handler;
}
///////////
void stack_free(const hstack_t stack) {
    if (stack < 0 || (unsigned int)stack >= g_table.size || g_table.entries == NULL) {
        return;
    }

    struct stack_entry* entry = &g_table.entries[stack];
    if (entry->reserved == 0) {
        return;
    }

    // Освобождаем все узлы стека
    struct node* current = entry->stack;
    while (current != NULL) {
        struct node* prev = current->prev;
        free(current);
        current = prev;
    }

    entry->reserved = 0;
    entry->stack = NULL;
    entry->size = 0;
}

int stack_valid_handler(const hstack_t stack) {
    if (stack < 0 || (unsigned int)stack >= g_table.size || g_table.entries == NULL) {
        return 1;
    }
    return (g_table.entries[stack].reserved == 0) ? 1 : 0;
}

unsigned int stack_size(const hstack_t stack) {
    if (stack_valid_handler(stack) != 0) {
        return 0u;
    }
    return g_table.entries[stack].size;
}

void stack_push(const hstack_t stack, const void* data_in, const unsigned int size) {
    if (stack_valid_handler(stack) != 0 || data_in == NULL || size == 0) {
        return;
    }

    struct stack_entry* entry = &g_table.entries[stack];
    
    // Создаем новый узел
    struct node* new_node = (struct node*)malloc(sizeof(struct node) + size);
    if (new_node == NULL) {
        return;
    }

    new_node->prev = entry->stack;
    new_node->size = size;
    memcpy(new_node->data, data_in, size);

    entry->stack = new_node;
    entry->size++;
}

unsigned int stack_pop(const hstack_t stack, void* data_out, const unsigned int size) {
    if (stack_valid_handler(stack) != 0 || data_out == NULL || size == 0) {
        return 0u;
    }

    struct stack_entry* entry = &g_table.entries[stack];
    if (entry->stack == NULL) {
        return 0u;
    }

    struct node* top = entry->stack;
    
    // Проверяем, достаточно ли размера буфера
    if (size < top->size) {
        return 0u;
    }

    // Копируем данные
    memcpy(data_out, top->data, top->size);
    unsigned int popped_size = top->size;

    // Удаляем узел
    entry->stack = top->prev;
    free(top);
    entry->size--;

    return popped_size;
}