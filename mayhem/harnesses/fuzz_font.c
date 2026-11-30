/* freeglut font API (src/fg_font.c + the bitmap/stroke font tables): length/width/height queries
 * and the GL draw paths for a fuzzed string and character codes. Byte 0 picks the font (one of the
 * 9 GLUT fonts or an unknown id), bytes 1..4 a character code, the rest is the string.
 * Kept across inputs: the glutInit state and one window with a current GL context (private Xvfb). */
#include <GL/freeglut.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "xvfb_spawn.h"

static void display(void) {}

int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    (void)argc; (void)argv;
    if (fg_spawn_xvfb() != 0) abort();
    int c = 1;
    char *a[] = { "fuzz_font", 0 };
    glutInit(&c, a);
    glutInitDisplayMode(GLUT_RGB);
    glutCreateWindow("fuzz");
    glutDisplayFunc(display);
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
{
    static void *fonts[10];
    fonts[0] = GLUT_BITMAP_9_BY_15; fonts[1] = GLUT_BITMAP_8_BY_13;
    fonts[2] = GLUT_BITMAP_TIMES_ROMAN_10; fonts[3] = GLUT_BITMAP_TIMES_ROMAN_24;
    fonts[4] = GLUT_BITMAP_HELVETICA_10; fonts[5] = GLUT_BITMAP_HELVETICA_12;
    fonts[6] = GLUT_BITMAP_HELVETICA_18; fonts[7] = GLUT_STROKE_ROMAN;
    fonts[8] = GLUT_STROKE_MONO_ROMAN; fonts[9] = (void *)fonts; /* not a font */
    if (n < 5) return 0;
    void *font = fonts[d[0] % 10];
    int ch;
    memcpy(&ch, d + 1, sizeof ch);
    unsigned char *s = malloc(n - 5 + 1);
    if (!s) return 0;
    memcpy(s, d + 5, n - 5);
    s[n - 5] = 0;

    if (d[0] % 10 >= 7) {
        glutStrokeLength(font, s);
        glutStrokeLengthf(font, s);
        glutStrokeWidth(font, ch);
        glutStrokeWidthf(font, ch);
        glutStrokeHeight(font);
        glutStrokeString(font, s);
        glutStrokeCharacter(font, ch);
    }
    if (d[0] % 10 < 7 || d[0] % 10 == 9) {
        glutBitmapLength(font, s);
        glutBitmapWidth(font, ch);
        glutBitmapHeight(font);
        glutBitmapString(font, s);
        glutBitmapCharacter(font, ch);
    }
    free(s);
    glFinish(); /* push the drawing out while the window exists */
    return 0;
}
