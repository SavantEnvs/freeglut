/* Known-answer functional tests for freeglut's public API (fonts, display string, menus, state).
 * Prints one "PASS <name>" / "FAIL <name> ..." line per check; mayhem/test.sh counts them. */
#include <GL/freeglut.h>
#include <stdio.h>
#include <string.h>
#include "xvfb_spawn.h"

static int fails;
#define CHECK(name, got, want) do { long g_ = (long)(got), w_ = (long)(want); \
    if (g_ == w_) printf("PASS %s\n", name); \
    else { printf("FAIL %s got=%ld want=%ld\n", name, g_, w_); fails++; } } while (0)

static void cb(int v) { (void)v; }
static void display(void) {}

int main(void)
{
    const unsigned char *hello = (const unsigned char *)"hello";
    /* display-mode string parser (no glutInit needed) */
    glutInitDisplayString("rgba double depth");
    if (fg_spawn_xvfb() != 0) { printf("FAIL xvfb\n"); return 1; }
    int c = 1; char *a[] = { "selftest", 0 };
    glutInit(&c, a);
    CHECK("display_string_mode", glutGet(GLUT_INIT_DISPLAY_MODE), GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitDisplayString("rgb single stencil alpha");
    CHECK("display_string_mode2", glutGet(GLUT_INIT_DISPLAY_MODE), GLUT_RGB | GLUT_SINGLE | GLUT_STENCIL | GLUT_ALPHA);

    CHECK("bitmap_8x13_length", glutBitmapLength(GLUT_BITMAP_8_BY_13, hello), 40);
    CHECK("bitmap_9x15_length", glutBitmapLength(GLUT_BITMAP_9_BY_15, hello), 45);
    CHECK("bitmap_9x15_width", glutBitmapWidth(GLUT_BITMAP_9_BY_15, 'W'), 9);
    CHECK("bitmap_8x13_height", glutBitmapHeight(GLUT_BITMAP_8_BY_13), 14);
    CHECK("bitmap_multiline_length", glutBitmapLength(GLUT_BITMAP_8_BY_13, (const unsigned char *)"ab\nabcd"), 32);
    CHECK("bitmap_helv12_length", glutBitmapLength(GLUT_BITMAP_HELVETICA_12, hello), 27);
    CHECK("stroke_mono_length", glutStrokeLength(GLUT_STROKE_MONO_ROMAN, hello), 524);
    CHECK("stroke_roman_length", glutStrokeLength(GLUT_STROKE_ROMAN, hello), 250);
    CHECK("stroke_out_of_range", glutStrokeWidth(GLUT_STROKE_ROMAN, 100000), 0);

    glutInitDisplayMode(GLUT_RGB);
    int win = glutCreateWindow("selftest");
    glutDisplayFunc(display);
    CHECK("window_id", win, 1);
    CHECK("window_current", glutGetWindow(), win);

    int m = glutCreateMenu(cb);
    CHECK("menu_current", glutGetMenu(), m);
    glutAddMenuEntry("one", 1);
    glutAddMenuEntry("two", 2);
    int sub = glutCreateMenu(cb);
    glutAddMenuEntry("inner", 3);
    glutSetMenu(m);
    glutAddSubMenu("sub", sub);
    CHECK("menu_num_items", glutGet(GLUT_MENU_NUM_ITEMS), 3);
    glutRemoveMenuItem(1);
    CHECK("menu_num_items_after_remove", glutGet(GLUT_MENU_NUM_ITEMS), 2);
    glutAddSubMenu("bad", 9999); /* unknown sub-menu id: ignored */
    CHECK("menu_bad_submenu_ignored", glutGet(GLUT_MENU_NUM_ITEMS), 2);
    glutDestroyMenu(sub);
    glutDestroyMenu(m);
    CHECK("menu_none_current", glutGetMenu(), 0);
    glutMainLoopEvent();
    return fails ? 1 : 0;
}
