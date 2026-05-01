#ifndef COLOR_SCHEME_H
#define COLOR_SCHEME_H

#include "raylib.h"
// raygui.h is included in the source file that uses this header

// Define color constants (RGBA format: 0xRRGGBBAA)
#define COLOR_BACKGROUND       0x1A1A1AFF  // Dark background
#define COLOR_FOREGROUND       0xFFFFFFFF  // White text
#define COLOR_TEXT             0xFFFFFFFF  // White text
#define COLOR_BORDER           0x333333FF  // Dark gray border
#define COLOR_BASE             0x2A2A2AFF  // Dark base for controls
#define COLOR_BASE_HOVER       0x3A3A3AFF  // Slightly lighter on hover (use FOCUSED for hover effect)
#define COLOR_BASE_PRESSED     0x1A1A1AFF  // Darker when pressed
#define COLOR_BASE_FOCUS       0x4A4A4AFF  // Light blue for focus
#define COLOR_BASE_DISABLED    0x1A1A1AFF  // Same as background for disabled
#define COLOR_LINE_DEFAULT     0x666666FF  // Gray lines
#define COLOR_LINE_FOCUS       0x00A0FFFF  // Cyan for focus lines

// Function to apply the color scheme
void ApplyColorScheme() {
    // Background colors
    GuiSetStyle(DEFAULT, BACKGROUND_COLOR, COLOR_BACKGROUND);
    GuiSetStyle(DEFAULT, BASE_COLOR_NORMAL, COLOR_BASE);
    GuiSetStyle(DEFAULT, BASE_COLOR_FOCUSED, COLOR_BASE_FOCUS);
    GuiSetStyle(DEFAULT, BASE_COLOR_PRESSED, COLOR_BASE_PRESSED);
    GuiSetStyle(DEFAULT, BASE_COLOR_DISABLED, COLOR_BASE_DISABLED);

    // Text colors
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, COLOR_TEXT);
    GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, COLOR_TEXT);
    GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, COLOR_TEXT);
    GuiSetStyle(DEFAULT, TEXT_COLOR_DISABLED, 0x666666FF);  // Gray for disabled text

    // Border colors
    GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, COLOR_BORDER);
    GuiSetStyle(DEFAULT, BORDER_COLOR_FOCUSED, COLOR_LINE_FOCUS);
    GuiSetStyle(DEFAULT, BORDER_COLOR_PRESSED, COLOR_BORDER);
    GuiSetStyle(DEFAULT, BORDER_COLOR_DISABLED, COLOR_BORDER);

    // Line colors
    GuiSetStyle(DEFAULT, LINE_COLOR, COLOR_LINE_DEFAULT);
    GuiSetStyle(DEFAULT, BORDER_WIDTH, 1);  // Border width

    // Specific control styles can be added here
    // For example, button specific colors
    GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, COLOR_BASE);
    GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, COLOR_BASE_HOVER);  // Use FOCUSED for hover effect
    GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, COLOR_BASE_PRESSED);
    GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, COLOR_FOREGROUND);

    // Slider specific
    GuiSetStyle(SLIDER, BASE_COLOR_NORMAL, COLOR_BASE);

    // Add more control-specific styles as needed
}

#endif // COLOR_SCHEME_H