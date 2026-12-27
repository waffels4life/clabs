#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#define PROCESS_NAME_SIZE 16
#define PROCESS_TABLE_SIZE_UINT_8 3

// Blueprint: no memory is allocated here
struct Device {
    uint8_t id;
    uint32_t speed;
    char name[50];
};

void work_with_device(void) {
    // Variable: memory is allocated here
    struct Device disk = { .id = 1, .speed = 500, .name = "disk0" };

    // you cannot revalue a string with '=', we have to use whatever this is:
    snprintf(disk.name, sizeof disk.name, "%s", "disk1");
    printf("%d %s %d\n", disk.id, disk.name, disk.speed);
}

struct Process {
    int pid;
    int priority;
    char name[PROCESS_NAME_SIZE];
};

void work_with_process(void) {
    const struct Process process_0 = { .pid = 0, .priority = 1, .name = "process0" };
    struct Process process_1 = process_0;

    process_1.pid = 1;
    const uint8_t n = snprintf(process_1.name, sizeof process_1.name, "%s", "process1");

    // array size = 16
    //
    // n = 8    -> OK         (8 chars + '\0')
    // n = 15   -> OK         (15 chars + '\0')
    // n = 16   -> TRUNCATED  (only 15 chars stored)
    // n = 30   -> TRUNCATED  (only 15 chars stored)
    if (n < 0 || (size_t) n >= sizeof process_1.name) {
        fprintf(stderr, "process name error\n");
        return;
    }

    printf("%d %d %s\n", process_0.pid, process_0.priority, process_0.name);
    printf("%d %d %s\n", process_1.pid, process_1.priority, process_1.name);
}

void work_with_process_ptr(void) {
    struct Process process_0 = { .pid = 0, .priority = 1, .name = "process0" };
    struct Process *process = &process_0;
    process->priority = 2; // same as (*process).priority = 2;
}

static void print_process(const struct Process *process) {
    if (process == NULL) { return; }
    printf("%d, %d, %s\n", process->pid, process->priority, process->name);
}
static bool raise_priority(struct Process *process) {
    if (process == NULL || process->priority == INT_MAX) { return false; }
    process->priority += 0x1;
    return true;
}

static void print_struct_sizes(void) {
    struct A {
        char x;
        char y;
        char z;
    };
    struct B {
        int x;
        char y;
        char z;
    };

    // struct A { char x, y, z; }         size = 3
    // offset: x=0, y=1, z=2              no padding
    //
    // struct B { int x; char y, z; }     size = 8
    // offset: x=0, y=4, z=5              2 bytes padding at the end

    struct A *a;
    struct B *b;
    printf("%zu %zu %zu %zu \n",
        sizeof(a->x),
        sizeof(a->y),
        sizeof(a->z),
        sizeof(struct A));
    printf("%zu %zu %zu %zu \n",
        sizeof(b->x),
        sizeof(b->y),
        sizeof(b->z),
        sizeof(struct B));

    struct C {
        char x;
        int z;
        double y;
    };
    struct C *c;
    printf("%zu %zu %zu %zu \n",
        sizeof(c->x),
        sizeof(c->y),
        sizeof(c->z),
        sizeof(struct C));
}

struct Process process_table[PROCESS_TABLE_SIZE_UINT_8] = {
    { .pid = 1, .priority = 2, .name = "init" },
    { .pid = 2, .priority = 9, .name = "shell" },
    { .pid = 3, .priority = 5, .name = "editor" },
};


struct Process *find_highest_priority(const struct Process *items, const size_t count) {
    if (items == NULL || count == 0) { return NULL; }
    const struct Process *highest_priority = &items[0];
    for (size_t i = 1; i < count; i++) {
        if (items[i].priority > highest_priority->priority) {
            highest_priority = &items[i];
        }
    }
    return highest_priority;

    // const size_t table_size = sizeof(process_table) / sizeof(process_table[0]);
    // find_highest_priority(process_table, table_size);
}

struct Memory {size_t used; size_t limit;};
struct Task {int pid; struct Memory memory;};

bool task_allocate(struct Task *task, const size_t amount) {
    if (task == NULL || task->memory.used > task->memory.limit) {
        return false;
    }
    if (amount > task->memory.limit - task->memory.used) {
        return false;
    }
    task->memory.used += amount;
    return true;
}

int task_allocate_executor(void) {
    struct Task task = { .pid = 1, .memory = { .used = 100, .limit = 500 } };

    if (!task_allocate(&task, 50)) {
        fprintf(stderr, "Not enough available space.\n");
        return 1;
    }
    printf("used: %zu, free: %zu\n",
           task.memory.used, task.memory.limit - task.memory.used);
    return 0;
}

bool task_release(struct Task *task, const size_t amount) {
    if (task == NULL || amount > task->memory.used) {
        return false;
    }
    task->memory.used -= amount;
    return true;
}

void task_release_executor(void) {
    struct Task task = { .pid = 1, .memory = { .used = 100, .limit = 500 } };

    assert(!task_release(&task, 200));
    assert(task.memory.used == 100);
    assert(task_release(&task, task.memory.used));
    assert(task.memory.used == 0);
    printf("all good");
}

void task_malloc_executor(void) {
    struct Task *task = malloc(sizeof *task);
    if (task == NULL) { return; }
    *task = (struct Task){ .pid = 1, .memory = { .used = 0, .limit = 500 } };
    free(task);
    task = NULL;
}

struct Memory *memory_create(const uint32_t used, const uint32_t limit) {
    struct Memory *memory = malloc(sizeof *memory);
    if (memory == NULL) { return NULL; }
    *memory = (struct Memory){ .used = used, .limit = limit };
    return memory;
}
void memory_destroy(struct Memory **memory) {
    if (memory == NULL) { return; }
    free(*memory); *memory = NULL;
}

void mem_work_station(void) {
    struct Memory *memory = memory_create(1, 5);
    if (memory == NULL) { return; }
    printf("%zu, %zu", memory->used, memory->limit);
    memory->used = 3;
    memory->limit = 10;
    printf("%zu, %zu", memory->used, memory->limit);
    memory_destroy(&memory);
}


int main(void) {
    mem_work_station();
    return 0;
}