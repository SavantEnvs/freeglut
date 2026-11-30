/* freeglut menu API (src/fg_menu.c, fg_structure.c, x11/fg_menu_x11.c) driven by an op stream.
 * Each op: 1 opcode byte, 1 argument byte, 1 length byte, then <length> label bytes (NUL-terminated
 * copy). Menu ids passed to the API come from the input too, so unknown/destroyed ids are reached.
 * Kept across inputs on purpose: the glutInit state and one window (created once, Xvfb is private).
 * Every menu an input creates is destroyed before returning and the current menu is reset, so each
 * input starts from the same state. */
#include <GL/freeglut.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "xvfb_spawn.h"

#define MAX_MENUS 6
static int win;
static void menu_cb(int v) { (void)v; }
static void display(void) {}

static void *font_of(uint8_t b)
{
    static void *fonts[] = {
        GLUT_BITMAP_9_BY_15, GLUT_BITMAP_8_BY_13, GLUT_BITMAP_TIMES_ROMAN_10,
        GLUT_BITMAP_TIMES_ROMAN_24, GLUT_BITMAP_HELVETICA_10, GLUT_BITMAP_HELVETICA_12,
        GLUT_BITMAP_HELVETICA_18, GLUT_STROKE_ROMAN, GLUT_STROKE_MONO_ROMAN,
    };
    return fonts[b % (sizeof fonts / sizeof fonts[0])];
}

int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    (void)argc; (void)argv;
    if (fg_spawn_xvfb() != 0) abort();
    int c = 1;
    char *a[] = { "fuzz_menu", 0 };
    glutInit(&c, a);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    win = glutCreateWindow("fuzz");
    glutDisplayFunc(display);
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
{
    char label[256];
    int menus[MAX_MENUS];
    int nm = 0;
    size_t i = 0;

    glutSetWindow(win);
    while (i + 3 <= n) {
        uint8_t op = d[i], arg = d[i + 1];
        size_t l = d[i + 2];
        i += 3;
        if (l > n - i) l = n - i;
        memcpy(label, d + i, l);
        label[l] = 0;
        i += l;
        /* a menu id: mostly one we created, sometimes an arbitrary small id */
        int mid = (arg & 0x80 || nm == 0) ? (int)(arg & 0x0f) - 2 : menus[arg % nm];
        int item = (int)(arg & 0x0f) - 1;
        switch (op % 14) {
        case 0: if (nm < MAX_MENUS) menus[nm++] = glutCreateMenu(menu_cb); break;
        case 1: glutAddMenuEntry(label, arg); break;
        case 2: glutAddSubMenu(label, mid); break;
        case 3: glutChangeToMenuEntry(item, label, arg); break;
        case 4: glutChangeToSubMenu(item, label, mid); break;
        case 5: glutRemoveMenuItem(item); break;
        case 6: glutSetMenu(mid); break;
        case 7: glutAttachMenu(arg % 3); break;
        case 8: glutDetachMenu(arg % 3); break;
        case 9: glutSetMenuFont(mid, font_of(arg)); break;
        case 10: glutGet(GLUT_MENU_NUM_ITEMS); glutGetMenu(); break;
        case 11: glutMainLoopEvent(); break;
        case 12: if (nm) { int k = arg % nm; glutDestroyMenu(menus[k]); menus[k] = menus[--nm]; } break;
        case 13: glutSetMenu(0); break;
        }
    }
    for (int k = 0; k < nm; k++) glutDestroyMenu(menus[k]);
    glutSetWindow(win);
    glutMainLoopEvent();
    return 0;
}
