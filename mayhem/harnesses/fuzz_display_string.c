/* glutInitDisplayString(): freeglut's display-mode string tokenizer (src/fg_init.c).
 * Needs no glutInit and no X display. */
#include <GL/freeglut.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    char *s = malloc(size + 1);
    if (!s) return 0;
    memcpy(s, data, size);
    s[size] = 0;
    glutInitDisplayString(s);
    free(s);
    return 0;
}
