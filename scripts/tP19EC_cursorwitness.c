/* tP19E-CORNERCURSOR live witness (outside observer, no game modification):
 * warp the pointer to a given window-relative coordinate, then ask the X server
 * what the CURRENT cursor image is via XFIXES. The ported law says: at a
 * 640x480 corner pixel the cursor must be the vendor's 78x47 glyph (mouse.shp
 * k4..k7) with its hotspot at the corner of the image; away from a corner it
 * must be the ordinary arrow (not 78x47).
 *
 * build: gcc tP19EC_cursorwitness.c -o tP19EC_cursorwitness -lX11 -lXfixes \
 *          /usr/lib/x86_64-linux-gnu/libXtst.so.6
 *        (the XTest HEADER is absent on this box; libXtst.so.6 is present, so
 *        XTestFakeKeyEvent is declared by hand below — used only to hold
 *        Shift_L down for the suppressor leg.)
 * usage: ./w <x> <y> [shift]     (window-relative logical coords; pass a third
 *        argument to hold Shift_L while warping and reading the cursor)
 * run:   DISPLAY=:79 with the game up on that display, e.g.
 *          Xvfb :79 -screen 0 1024x768x24 &
 *          DISPLAY=:79 SDL_VIDEODRIVER=x11 rewrite/build/ascendancy \
 *              --ui --resume --campaign 999 --no-audio --seed 9 &
 *          DISPLAY=:79 ./tP19EC_cursorwitness 639 479
 */
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/keysym.h>
#include <X11/extensions/Xfixes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* libXtst prototype declared by hand: the XTest header is absent on this box,
 * libXtst.so.6 is present (tP19E-CORNERCURSOR witness only). */
extern int XTestFakeKeyEvent(Display* d, unsigned int keycode, int is_press, unsigned long delay);

static Window find_win(Display* d, Window root, const char* want) {
    Window rr, parent, *kids = NULL;
    unsigned n = 0;
    XQueryTree(d, root, &rr, &parent, &kids, &n);
    for (unsigned i = 0; i < n; i++) {
        Atom actual; int fmt; unsigned long ni, na; unsigned char* data = NULL;
        if (XGetWindowProperty(d, kids[i], XA_WM_NAME, 0, 64, False, XA_STRING,
                               &actual, &fmt, &ni, &na, &data) == Success && data) {
            int hit = strstr((char*)data, want) != NULL;
            XFree(data);
            if (hit) { Window hitw = kids[i]; XFree(kids); return hitw; }
        }
        Window sub = find_win(d, kids[i], want);
        if (sub) { XFree(kids); return sub; }  /* sub is an id, not kids memory */
    }
    if (kids) XFree(kids);
    return 0;
}

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: w <x> <y>\n"); return 2; }
    int x = atoi(argv[1]), y = atoi(argv[2]);
    int shift = argc > 3;  /* argv[3] present => hold Shift_L while warping */
    Display* d = XOpenDisplay(NULL);
    if (!d) { fprintf(stderr, "no display\n"); return 1; }
    int ev = 0, er = 0;
    if (!XFixesQueryExtension(d, &ev, &er)) { fprintf(stderr, "no XFIXES\n"); return 1; }
    Window root = DefaultRootWindow(d);
    Window w = find_win(d, root, "Ascendancy");
    if (!w) { fprintf(stderr, "no Ascendancy window\n"); return 1; }
    int wx = 0, wy = 0; Window child;
    XTranslateCoordinates(d, w, root, 0, 0, &wx, &wy, &child);
    /* The window may be WM-scaled (t394: 640x480 asked, 512x384 shown). The
     * cursor image size is in WINDOW pixels either way; warp in window space. */
    XWindowAttributes wa; XGetWindowAttributes(d, w, &wa);
    if (shift) {
        unsigned int kc = XKeysymToKeycode(d, XK_Shift_L);
        if (!kc) { fprintf(stderr, "no Shift_L keycode\n"); return 1; }
        XSetInputFocus(d, w, RevertToParent, CurrentTime);
        XFlush(d);
        XTestFakeKeyEvent(d, kc, 1 /*press*/, 0);
        XFlush(d);
    }
    XWarpPointer(d, None, root, 0, 0, 0, 0, wx + x, wy + y);
    XFlush(d);
    for (int i = 0; i < 15; i++) { struct timespec ts = {0, 120 * 1000 * 1000}; nanosleep(&ts, NULL); XFlush(d); }
    XFixesCursorImage* ci = XFixesGetCursorImage(d);
    if (!ci) { fprintf(stderr, "no cursor image\n"); return 1; }
    unsigned long nonempty = 0, sum = 0;
    int minx = 1 << 30, maxx = -1, miny = 1 << 30, maxy = -1;
    for (int yy = 0; yy < ci->height; yy++)
        for (int xx = 0; xx < ci->width; xx++) {
            unsigned long p = ci->pixels[yy * ci->width + xx] & 0xFFFFFFFFul;
            if ((p >> 24) != 0) {
                nonempty++; sum += p;
                if (xx < minx) minx = xx; if (xx > maxx) maxx = xx;
                if (yy < miny) miny = yy; if (yy > maxy) maxy = yy;
            }
        }
    printf("QUERY%s x=%d y=%d window=%dx%d at=(%d,%d) -> cursor %dx%d hotspot(%d,%d) "
           "nonempty=%lu ink_bbox=%d,%d..%d,%d sum=%08lx\n",
           shift ? " SHIFT-HELD" : "", x, y, wa.width, wa.height, wx, wy, ci->width, ci->height,
           ci->xhot, ci->yhot, nonempty, minx, miny, maxx, maxy,
           sum & 0xFFFFFFFFul);
    XFree(ci);
    if (shift) {
        unsigned int kc = XKeysymToKeycode(d, XK_Shift_L);
        XTestFakeKeyEvent(d, kc, 0 /*release*/, 0);
        XFlush(d);
    }
    XCloseDisplay(d);
    return 0;
}
