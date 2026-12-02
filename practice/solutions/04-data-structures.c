#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/* P25 */
typedef struct Link {
    int value;
    struct Link *next;
} Link;

static Link *reverse_list(Link *current)
{
    Link *head = NULL;
    while (current != NULL) {
        Link *next = current->next;
        current->next = head;
        head = current;
        current = next;
    }
    return head;
}

/* P26 */
static bool balanced(const char *text)
{
    char stack[128];
    size_t depth = 0;
    for (; *text != '\0'; ++text) {
        char character = *text;
        if (character == '(' || character == '[' || character == '{') {
            if (depth == sizeof stack) {
                return false;
            }
            stack[depth++] = character;
            continue;
        }
        char opening;
        switch (character) {
        case ')': opening = '('; break;
        case ']': opening = '['; break;
        case '}': opening = '{'; break;
        default: return false;
        }
        if (depth == 0 || stack[--depth] != opening) {
            return false;
        }
    }
    return depth == 0;
}

/* P27 */
enum { SLOT_COUNT = 7 };

typedef struct {
    bool occupied;
    unsigned key;
} Slot;

static size_t probe(const Slot slots[SLOT_COUNT], unsigned key)
{
    size_t start = key % SLOT_COUNT;
    for (size_t step = 0; step < SLOT_COUNT; ++step) {
        size_t index = (start + step) % SLOT_COUNT;
        if (!slots[index].occupied || slots[index].key == key) {
            return index;
        }
    }
    return SLOT_COUNT;
}

static bool contains(const Slot slots[SLOT_COUNT], unsigned key)
{
    size_t index = probe(slots, key);
    return index < SLOT_COUNT && slots[index].occupied;
}

static bool insert_key(Slot slots[SLOT_COUNT], unsigned key)
{
    size_t index = probe(slots, key);
    if (index == SLOT_COUNT) {
        return false;
    }
    slots[index] = (Slot){.occupied = true, .key = key};
    return true;
}

/* P28 */
typedef struct TreeNode {
    int value;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

enum { POOL_SIZE = 5 };

typedef struct {
    TreeNode nodes[POOL_SIZE];
    size_t used;
    TreeNode *root;
} Tree;

/* Keep this Tree at a stable address while it stores pointers into its pool. */
static bool insert_node(Tree *tree, int value)
{
    TreeNode **link = &tree->root;
    while (*link != NULL) {
        if ((*link)->value == value) {
            return true;
        }
        link = value < (*link)->value ? &(*link)->left : &(*link)->right;
    }
    if (tree->used == POOL_SIZE) {
        return false;
    }
    TreeNode *node = &tree->nodes[tree->used++];
    *node = (TreeNode){.value = value};
    *link = node;
    return true;
}

static void inorder(const TreeNode *root, int *output, size_t *length)
{
    if (root != NULL) {
        inorder(root->left, output, length);
        output[(*length)++] = root->value;
        inorder(root->right, output, length);
    }
}

int main(void)
{
    Link third = {.value = 3};
    Link second = {.value = 2, .next = &third};
    Link first = {.value = 1, .next = &second};
    assert(reverse_list(&first) == &third);
    assert(third.next == &second && second.next == &first && first.next == NULL);
    assert(reverse_list(NULL) == NULL);
    assert(reverse_list(&first) == &first);

    assert(balanced("([]{})") && balanced(""));
    assert(!balanced("([)]") && !balanced("]") && !balanced("(") && !balanced("x"));
    char deep[130];
    memset(deep, '(', sizeof deep - 1);
    deep[sizeof deep - 1] = '\0';
    assert(!balanced(deep));

    Slot slots[SLOT_COUNT] = {0};
    for (unsigned i = 0; i < SLOT_COUNT; ++i) {
        assert(insert_key(slots, 1 + i * SLOT_COUNT));
    }
    assert(contains(slots, 1) && contains(slots, 8) && contains(slots, 15));
    assert(!contains(slots, 0) && !insert_key(slots, 0));
    assert(insert_key(slots, 8));

    Tree tree = {0};
    const int input[] = {5, 2, 8, 1, 3};
    for (size_t i = 0; i < sizeof input / sizeof input[0]; ++i) {
        assert(insert_node(&tree, input[i]));
    }
    assert(insert_node(&tree, 3) && !insert_node(&tree, 4));
    const int expected[] = {1, 2, 3, 5, 8};
    int output[POOL_SIZE];
    size_t length = 0;
    inorder(tree.root, output, &length);
    assert(length == POOL_SIZE);
    for (size_t i = 0; i < length; ++i) {
        assert(output[i] == expected[i]);
    }

    puts("P25-P28 passed");
    return 0;
}
