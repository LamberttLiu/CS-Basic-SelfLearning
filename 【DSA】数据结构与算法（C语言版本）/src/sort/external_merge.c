#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* 返回 1 表示读到完整整数，0 表示正常结束，-1 表示错误。 */
static int ReadValue(FILE *input, int *value)
{
    size_t bytes = fread(value, 1, sizeof *value, input);
    if (bytes == sizeof *value) {
        return 1;
    }
    if (bytes == 0 && !ferror(input)) {
        return 0;
    }
    return -1;
}

bool MergeFiles(FILE *left, FILE *right, FILE *output)
{
    int a = 0, b = 0;
    int haveA = ReadValue(left, &a);
    int haveB = ReadValue(right, &b);
    if (haveA < 0 || haveB < 0) {
        return false;
    }

    while (haveA == 1 || haveB == 1) {
        if (haveA == 1 && (haveB == 0 || a <= b)) {
            if (fwrite(&a, sizeof a, 1, output) != 1) {
                return false;
            }
            haveA = ReadValue(left, &a);
        } else {
            if (fwrite(&b, sizeof b, 1, output) != 1) {
                return false;
            }
            haveB = ReadValue(right, &b);
        }
        if (haveA < 0 || haveB < 0) {
            return false;
        }
    }
    return fflush(output) == 0;
}

int main(void)
{
    int a[] = {1, 4, 7};
    int b[] = {2, 3, 8};
    FILE *left = tmpfile();
    FILE *right = tmpfile();
    FILE *output = tmpfile();
    int status = EXIT_FAILURE;
    if (left == NULL || right == NULL || output == NULL) {
        goto cleanup;
    }
    if (fwrite(a, sizeof a[0], 3, left) != 3 ||
        fwrite(b, sizeof b[0], 3, right) != 3 ||
        fseek(left, 0, SEEK_SET) != 0 ||
        fseek(right, 0, SEEK_SET) != 0) {
        goto cleanup;
    }
    if (!MergeFiles(left, right, output) ||
        fseek(output, 0, SEEK_SET) != 0) {
        goto cleanup;
    }
    int value, state;
    bool first = true;
    while ((state = ReadValue(output, &value)) == 1) {
        printf("%s%d", first ? "" : " ", value);
        first = false;
    }
    putchar('\n');
    if (state == 0) {
        status = EXIT_SUCCESS;
    }

cleanup:
    if (left != NULL && fclose(left) != 0) status = EXIT_FAILURE;
    if (right != NULL && fclose(right) != 0) status = EXIT_FAILURE;
    if (output != NULL && fclose(output) != 0) status = EXIT_FAILURE;
    return status;
}
