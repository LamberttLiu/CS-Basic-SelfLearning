#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define MAX_RUNS 8

typedef struct {
    const int *data;
    size_t length;
} Run;

typedef struct {
    Run run[MAX_RUNS];
    size_t position[MAX_RUNS];
    size_t loser[MAX_RUNS];
    size_t k, base, winner;
} LoserTree;

static bool Earlier(const LoserTree *tree, size_t a, size_t b)
{
    bool liveA = a < tree->k && tree->position[a] < tree->run[a].length;
    bool liveB = b < tree->k && tree->position[b] < tree->run[b].length;
    if (liveA != liveB) {
        return liveA;
    }
    if (!liveA) {
        return a < b;
    }
    int valueA = tree->run[a].data[tree->position[a]];
    int valueB = tree->run[b].data[tree->position[b]];
    if (valueA != valueB) {
        return valueA < valueB;
    }
    return a < b;
}

/* 返回本子树的胜者，在内部结点保存败者编号。 */
static size_t Build(LoserTree *tree, size_t node)
{
    if (node >= tree->base) {
        return node - tree->base;
    }
    size_t a = Build(tree, node * 2);
    size_t b = Build(tree, node * 2 + 1);
    if (Earlier(tree, a, b)) {
        tree->loser[node] = b;
        return a;
    }
    tree->loser[node] = a;
    return b;
}

/* 只在原总胜者所属段前进一步后调用。 */
static void Replay(LoserTree *tree)
{
    size_t candidate = tree->winner;
    size_t node = (tree->base + candidate) / 2;
    while (node > 0) {
        size_t opponent = tree->loser[node];
        if (Earlier(tree, opponent, candidate)) {
            tree->loser[node] = candidate;
            candidate = opponent;
        }
        node /= 2;
    }
    tree->winner = candidate;
}

bool MergeRuns(const Run input[], size_t k, int output[],
               size_t capacity, size_t *written)
{
    if (written == NULL || k > MAX_RUNS || (k > 0 && input == NULL)) {
        return false;
    }
    *written = 0;
    LoserTree tree = {0};
    tree.k = k;
    tree.base = 1;
    while (tree.base < k) {
        tree.base *= 2;
    }
    size_t total = 0;
    for (size_t i = 0; i < k; ++i) {
        if (input[i].length > capacity - total ||
            (input[i].length > 0 && input[i].data == NULL)) {
            return false;
        }
        total += input[i].length;
        tree.run[i] = input[i];
    }
    if (total > 0 && output == NULL) {
        return false;
    }
    tree.winner = Build(&tree, 1);
    while (tree.winner < k &&
           tree.position[tree.winner] < tree.run[tree.winner].length) {
        size_t w = tree.winner;
        output[(*written)++] = tree.run[w].data[tree.position[w]++];
        Replay(&tree);
    }
    return true;
}

int main(void)
{
    int a[] = {1, 9, 17};
    int b[] = {3, 8, 20};
    int c[] = {2, 6, 15};
    int d[] = {4, 5, 16};
    Run input[] = {{a, 3}, {b, 3}, {c, 3}, {d, 3}};
    int output[12];
    size_t written;
    if (!MergeRuns(input, 4, output, 12, &written)) {
        return 1;
    }
    for (size_t i = 0; i < written; ++i) {
        printf("%s%d", i == 0 ? "" : " ", output[i]);
    }
    putchar('\n');
    return 0;
}
