module;

#include <X11/Xlib.h>

export module xwindow;

import <iostream>;
import <string>;
import <vector>;

export class Xwindow {
    Display *d;
    Window w;
    int s;
    GC gc;
    std::vector<unsigned long> colours;

    Xwindow(const Xwindow &);
    Xwindow &operator=(const Xwindow &);

public:
    Xwindow(int width=500, int height=500);  // Constructor; displays the window.
    ~Xwindow();                              // Destructor; destroys the window.

    // Available colours.
    enum {White=0, Black, Red, Green, Blue, Cyan, Yellow, Magenta, Orange, Brown};

    // Draws a rectangle
    void fillRectangle(int x, int y, int width, int height, int colour=Black);

    // Draws a string
    void drawString(int x, int y, std::string msg);
};

