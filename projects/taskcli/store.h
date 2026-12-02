#ifndef C_TUTORIAL_TASK_STORE_H
#define C_TUTORIAL_TASK_STORE_H

#include <stdbool.h>
#include <stddef.h>

enum { TITLE_LIMIT = 120 };

typedef struct {
    bool done;
    char title[TITLE_LIMIT + 1];
} Task;

typedef struct {
    Task *items;
    size_t length;
    size_t capacity;
} TaskList;

/* Initialize lists with {0}. Destroy even after a partial load fails. */
void task_list_destroy(TaskList *list);
const char *task_list_load(const char *path, TaskList *list);

/* Status functions return NULL on success or a static diagnostic on failure. */
const char *task_store_init(const char *path);
const char *task_store_add(const char *path, const char *title);
const char *task_store_complete(const char *path, const TaskList *list, size_t id);
bool task_parse_id(const char *text, size_t *result);

#endif
