#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE "Raw GUI Counter"
#define W_WIDTH 400
#define W_HEIGHT 300
#define W_POSITION_X 100
#define W_POSITION_Y 100

#define BUTTON_X 150
#define BUTTON_Y 100
#define BUTTON_WIDTH 100
#define BUTTON_HEIGHT 50
#define PADDING_X 20
#define PADDING_Y 30
#define TEXT_OFFSET_Y 20


typedef struct {
    int counter;
} AppState;


void draw(Display* display, Window window, GC gc, AppState* state) {

    // Clear everything before drawing again
    XClearWindow(display, window);

    // Draw button
    XDrawRectangle(display, window, gc,
                   BUTTON_X, BUTTON_Y,
                   BUTTON_WIDTH, BUTTON_HEIGHT);

    const char* buttonText = "Counter";

    // Calculate center

    // center = position + size / 2
    int centerX = BUTTON_X + BUTTON_WIDTH / 2;
    int centerY = BUTTON_Y + BUTTON_HEIGHT / 2;

    // Get text sizes from display server
    XFontStruct* fontInfo = XQueryFont(display, XGContextFromGC(gc));
    int textWidth = XTextWidth(fontInfo, buttonText, strlen(buttonText));
    int textHeightOffset = 5;

    int textX = centerX - textWidth / 2;
    int textY = centerY + textHeightOffset;

    // Draw button text
    XDrawString(display, window, gc,
                textX, textY,
                buttonText, strlen(buttonText));

    char text[64];

    snprintf(text, sizeof(text),
             "You clicked %d time(s)!", state->counter);

    // Draw counter text below the button
    XDrawString(display, window, gc,
                BUTTON_X,
                BUTTON_Y + BUTTON_HEIGHT + TEXT_OFFSET_Y,
                text, strlen(text));
}

int main() {

    // Open connection with grafiphical server (X11)
    Display *display = XOpenDisplay(NULL);

    // Obviously, if we cannot connect to the display, we cannot do anything
    if (display == NULL) {
        printf("Cannot open display\n");
        return 1;
    }

    int screen = DefaultScreen(display);
    Window root = RootWindow(display, screen);

    // Create base window
    Window window = XCreateSimpleWindow(
        display,
        root,
        W_POSITION_X, W_POSITION_Y,
        W_WIDTH, W_HEIGHT,
        // Border size
        1,
        // Black border
        BlackPixel(display, screen),
        // White background
        WhitePixel(display, screen)
    );

    // Receive redraw events and mouse click events from display server
    XSelectInput(
        display,
        window,
        ExposureMask | ButtonPressMask
    );

    // Show the window
    XMapWindow(display, window);
    // Set the window title
    XStoreName(display, window, TITLE);

    // Create graphics context
    GC gc = XCreateGC(display, window, 0, NULL);

    // State:
    // Counter for the number of clicks on the button
    AppState state = {0};

    // Event Loop
    while (1) {

        XEvent event;

        // Wait until we receive an event from the display server
        XNextEvent(display, &event);

        // For now, we only care about redraw events and mouse click events
        if (event.type == Expose) {
            draw(display, window, gc, &state);
        }

        if (event.type == ButtonPress) {

            // Check if the click is within the button area
            int x = event.xbutton.x;
            int y = event.xbutton.y;

            if (x >= 150 && x <= 250 &&
                y >= 100 && y <= 150) {

                state.counter++;

                draw(display, window, gc, &state);
            }
        }
    }

    return 0;
}