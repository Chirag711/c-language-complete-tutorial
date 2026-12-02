#include "store.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int usage(void)
{
    fputs("usage: taskcli PATH init|list|add TITLE|done ID\n", stderr);
    return EXIT_FAILURE;
}

static const char *print_tasks(const TaskList *list)
{
    for (size_t i = 0; i < list->length; ++i) {
        const Task *task = &list->items[i];
        if (printf("%zu [%c] %s\n", i + 1, task->done ? 'x' : ' ', task->title) < 0) {
            return "could not print the tasks";
        }
    }
    return fflush(stdout) == 0 ? NULL : "could not flush task output";
}

static int report(const char *error)
{
    if (error == NULL) {
        return EXIT_SUCCESS;
    }
    fprintf(stderr, "taskcli: %s\n", error);
    return EXIT_FAILURE;
}

int main(int argc, char *argv[])
{
    if (argc < 3) {
        return usage();
    }
    const char *path = argv[1];
    const char *command = argv[2];
    if (strcmp(command, "init") == 0) {
        return argc == 3 ? report(task_store_init(path)) : usage();
    }
    bool list_command = strcmp(command, "list") == 0;
    bool add_command = strcmp(command, "add") == 0;
    bool done_command = strcmp(command, "done") == 0;
    if (!(list_command || add_command || done_command) || argc != (list_command ? 3 : 4)) {
        return usage();
    }
    size_t id = 0;
    if (done_command && !task_parse_id(argv[3], &id)) {
        return report("ID must be a positive decimal integer without leading zeros");
    }

    TaskList list = {0};
    const char *error = task_list_load(path, &list);
    if (error == NULL) {
        if (list_command) {
            error = print_tasks(&list);
        } else if (add_command) {
            error = task_store_add(path, argv[3]);
        } else {
            error = task_store_complete(path, &list, id);
        }
    }
    task_list_destroy(&list);
    return report(error);
}
