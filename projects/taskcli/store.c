#include "store.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RECORD_CAPACITY (TITLE_LIMIT + sizeof(size_t) * CHAR_BIT + 4)

bool task_parse_id(const char *text, size_t *result)
{
    if (*text < '1' || *text > '9') {
        return false;
    }
    size_t value = 0;
    for (; *text != '\0'; ++text) {
        if (*text < '0' || *text > '9') {
            return false;
        }
        size_t digit = (size_t)(*text - '0');
        if (value > (SIZE_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    *result = value;
    return true;
}

static bool valid_title(const char *title)
{
    bool visible = false;
    size_t length = 0;
    for (; *title != '\0'; ++title) {
        unsigned char byte = (unsigned char)*title;
        if (length == TITLE_LIMIT || byte < 32 || byte == 127) {
            return false;
        }
        ++length;
        if (byte != ' ') {
            visible = true;
        }
    }
    return visible;
}

static bool add_task(TaskList *list, const char *title)
{
    if (list->length == list->capacity) {
        size_t maximum = SIZE_MAX / sizeof *list->items;
        if (list->capacity > maximum / 2 || maximum < 4) {
            return false;
        }
        size_t capacity = list->capacity == 0 ? 4 : list->capacity * 2;
        Task *items = realloc(list->items, capacity * sizeof *items);
        if (items == NULL) {
            return false;
        }
        list->items = items;
        list->capacity = capacity;
    }
    Task *task = &list->items[list->length++];
    task->done = false;
    memcpy(task->title, title, strlen(title) + 1);
    return true;
}

static bool pending(const TaskList *list, size_t id)
{
    return id > 0 && id <= list->length && !list->items[id - 1].done;
}

static const char *apply_record(TaskList *list, const char *record, size_t length)
{
    if (length < 3 || record[1] != '\t') {
        return "invalid log record";
    }
    if (record[0] == 'A' && valid_title(record + 2)) {
        return add_task(list, record + 2) ? NULL : "out of memory while loading tasks";
    }
    size_t id;
    if (record[0] == 'D' && task_parse_id(record + 2, &id) && pending(list, id)) {
        list->items[id - 1].done = true;
        return NULL;
    }
    return "invalid log record";
}

const char *task_list_load(const char *path, TaskList *list)
{
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        return "cannot open the log; use init for a new log";
    }
    const char *error = NULL;
    char record[RECORD_CAPACITY];
    size_t length = 0;
    int byte;
    while ((byte = fgetc(file)) != EOF) {
        if (byte == '\n') {
            record[length] = '\0';
            error = apply_record(list, record, length);
            if (error != NULL) {
                break;
            }
            length = 0;
        } else if (byte == 0 || length == sizeof record - 1) {
            error = "invalid or overlong log record";
            break;
        } else {
            ((unsigned char *)record)[length++] = (unsigned char)byte;
        }
    }
    if (error == NULL) {
        if (ferror(file)) {
            error = "could not read the log completely";
        } else if (length != 0) {
            error = "incomplete final log record";
        }
    }
    if (fclose(file) != 0 && error == NULL) {
        error = "could not close the log";
    }
    return error;
}

void task_list_destroy(TaskList *list)
{
    free(list->items);
    *list = (TaskList){0};
}

const char *task_store_init(const char *path)
{
    FILE *file = fopen(path, "wbx");
    if (file == NULL) {
        return "cannot create a new log at this path";
    }
    return fclose(file) == 0 ? NULL : "could not close the new log";
}

static const char *append_record(const char *path, const char *record)
{
    FILE *file = fopen(path, "ab");
    if (file == NULL) {
        return "cannot open the log for appending";
    }
    int write_status = fputs(record, file);
    int close_status = fclose(file);
    return write_status == EOF || close_status != 0 ? "could not write the complete record" : NULL;
}

const char *task_store_add(const char *path, const char *title)
{
    if (!valid_title(title)) {
        return "title must contain 1-120 bytes, include a non-space byte, and omit control bytes";
    }
    char record[RECORD_CAPACITY];
    int length = snprintf(record, sizeof record, "A\t%s\n", title);
    if (length < 0 || (size_t)length >= sizeof record) {
        return "could not format the add record";
    }
    return append_record(path, record);
}

const char *task_store_complete(const char *path, const TaskList *list, size_t id)
{
    if (!pending(list, id)) {
        return "no pending task with that ID";
    }
    char record[RECORD_CAPACITY];
    int length = snprintf(record, sizeof record, "D\t%zu\n", id);
    if (length < 0 || (size_t)length >= sizeof record) {
        return "could not format the completion record";
    }
    return append_record(path, record);
}
