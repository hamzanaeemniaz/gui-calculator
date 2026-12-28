//Name: Hamza Naeem
//Roll number: 250201080
//Section: CS07 A

// Simple GUI Calculator Assignment (Raylib)
#include "raylib.h"
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>

// ---------- Constants ----------
const int SCREEN_W  = 400;
const int SCREEN_H  = 560;
const int MAX_INPUT = 15;          // max characters in the input

// Button layout
const int MARGIN  = 12;
const int GAP     = 10;
const int BTN_W   = (SCREEN_W - 2 * MARGIN - 3 * GAP) / 4;   // 86 px
const int BTN_H   = 60;
const int BTN_TOP = 200;           // y where the button grid starts

// ---------- Colors ----------
const Color BG_COLOR    = {12, 14, 22, 255};
const Color PANEL       = {24, 28, 40, 255};
const Color EDGE        = {90, 110, 150, 255};
const Color TEXT_COLOR  = {230, 235, 245, 255};
const Color ACCENT      = {90, 200, 255, 255};
const Color BTN_COLOR   = {45, 52, 72, 255};
const Color OP_COLOR    = {60, 90, 140, 255};
const Color CLEAR_COLOR = {170, 60, 70, 255};
const Color EQ_COLOR    = {50, 150, 100, 255};

// ---------- Button definition ----------
struct Button {
    std::string label;
    int col;
    int row;
    int span = 1;   // number of columns the button covers
};

const std::vector<Button> buttons = {
    {"C", 0, 0, 2}, {"DEL", 2, 0}, {"/", 3, 0},
    {"7", 0, 1},    {"8", 1, 1},   {"9", 2, 1},  {"*", 3, 1},
    {"4", 0, 2},    {"5", 1, 2},   {"6", 2, 2},  {"-", 3, 2},
    {"1", 0, 3},    {"2", 1, 3},   {"3", 2, 3},  {"+", 3, 3},
    {"0", 0, 4, 2}, {".", 2, 4},   {"=", 3, 4}
};

// ---------- Calculator state ----------
std::string input   = "";     // what the user is typing
std::string history = "";     // last full expression, e.g. "12+3 ="
bool fresh    = false;        // true right after "=" (next digit starts new number)
bool hasError = false;        // true after a division by zero

// ---------- Helpers ----------
bool isOpChar(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Format a number: "14" stays "14", 0.5 stays "0.5"
std::string formatNumber(double v) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%.10g", v);
    return std::string(buf);
}

// Returns true if the number currently being typed already has a '.'
bool currentNumberHasDot() {
    for (int i = (int)input.size() - 1; i >= 0; i--) {
        if (input[i] == '.') return true;
        if (isOpChar(input[i])) return false;
    }
    return false;
}

// ---------- Evaluator ----------
// Pass 1 handles * and /, pass 2 handles + and -.
bool evaluate(const std::string& expr, double& result) {
    std::string s = expr;
    if (!s.empty() && s[0] == '-') s = "0" + s;   // allow a leading minus

    // Split into numbers and operators
    std::vector<double> nums;
    std::vector<char> ops;
    std::string cur;

    for (char ch : s) {
        if ((ch >= '0' && ch <= '9') || ch == '.') {
            cur += ch;
        } else {                       // operator
            nums.push_back(atof(cur.c_str()));
            ops.push_back(ch);
            cur.clear();
        }
    }
    if (!cur.empty()) nums.push_back(atof(cur.c_str()));
    else if (!ops.empty()) ops.pop_back();   // ignore a trailing operator

    // Pass 1: * and /
    std::vector<double> n2;
    std::vector<char> o2;
    n2.push_back(nums[0]);
    for (size_t i = 0; i < ops.size(); i++) {
        double v = nums[i + 1];
        if (ops[i] == '*') {
            n2.back() *= v;
        } else if (ops[i] == '/') {
            if (v == 0) return false;          // division by zero
            n2.back() /= v;
        } else {
            o2.push_back(ops[i]);              // + or - waits for pass 2
            n2.push_back(v);
        }
    }

    // Pass 2: + and -
    double total = n2[0];
    for (size_t i = 0; i < o2.size(); i++) {
        if (o2[i] == '+') total += n2[i + 1];
        else              total -= n2[i + 1];
    }

    result = total;
    return true;
}

// ---------- Handling button presses (mouse or keyboard) ----------
void press(const std::string& label) {
    if (label == "C") {
        input.clear();
        history.clear();
        fresh = false;
        hasError = false;
        return;
    }

    if (hasError) {                 // any key after an error starts over
        input.clear();
        hasError = false;
    }

    if (label == "DEL") {
        if (!input.empty()) input.pop_back();
        return;
    }

    if (label == "=") {
        if (input.empty()) return;
        double r = 0;
        history = input + " =";
        if (evaluate(input, r)) {
            input = formatNumber(r);
        } else {
            input = "Error";
            hasError = true;
        }
        fresh = true;
        return;
    }

    if (label == "+" || label == "-" || label == "*" || label == "/") {
        if (input.empty()) {
            if (label == "-") input = "-";   // allow a negative start
            return;
        }
        char last = input.back();
        if (isOpChar(last)) {
            if (input.size() == 1) return;   // only a lone "-" so far
            input.back() = label[0];         // replace the previous operator
        } else {
            if ((int)input.size() >= MAX_INPUT) return;
            input += label;
        }
        fresh = false;                       // continue calculating with the result
        return;
    }

    // Digits and '.'
    if (fresh) {
        input.clear();
        fresh = false;
    }
    if (label == ".") {
        if (currentNumberHasDot()) return;
        if (input.empty() || isOpChar(input.back())) input += "0";
    }
    if ((int)input.size() >= MAX_INPUT) return;
    if (input == "0" && label != ".") {  // avoid "007"
        input = label;
        return;
    }
    input += label;
}

// ---------- Drawing ----------
Rectangle buttonRect(const Button& b) {
    int x = MARGIN + b.col * (BTN_W + GAP);
    int y = BTN_TOP + b.row * (BTN_H + GAP);
    int w = b.span * BTN_W + (b.span - 1) * GAP;
    return Rectangle{(float)x, (float)y, (float)w, (float)BTN_H};
}

Color colorFor(const std::string& label) {
    if (label == "=")                     return EQ_COLOR;
    if (label == "C" || label == "DEL")   return CLEAR_COLOR;
    if (isOpChar(label[0]))               return OP_COLOR;
    return BTN_COLOR;
}

void drawDisplay() {
    Rectangle box = {(float)MARGIN, 20, (float)(SCREEN_W - 2 * MARGIN), 160};
    DrawRectangleRounded(box, 0.1f, 8, PANEL);
    DrawRectangleLinesEx(box, 2, EDGE);

    int right = MARGIN + (SCREEN_W - 2 * MARGIN) - 16;

    // Small line: last full expression
    int hw = MeasureText(history.c_str(), 20);
    DrawText(history.c_str(), right - hw, 50, 20, ACCENT);

    // Big line: current input or result
    std::string shown = input.empty() ? "0" : input;
    int sw = MeasureText(shown.c_str(), 40);
    DrawText(shown.c_str(), right - sw, 100, 40, TEXT_COLOR);
}

void drawButton(const Button& b, Rectangle r, bool hover) {
    Color c = colorFor(b.label);
    if (hover) c = Fade(c, 0.75f);       // slightly dim when hovered

    DrawRectangleRounded(r, 0.25f, 8, c);

    int fontSize = 28;
    int tw = MeasureText(b.label.c_str(), fontSize);
    DrawText(b.label.c_str(),
             (int)r.x + ((int)r.width - tw) / 2,
             (int)r.y + ((int)r.height - fontSize) / 2,
             fontSize, TEXT_COLOR);
}

// ---------- Input from keyboard ----------
void handleKeyboard() {
    int ch = GetCharPressed();
    while (ch > 0) {
        if ((ch >= '0' && ch <= '9') || ch == '.' || isOpChar((char)ch) || ch == '=') {
            press(std::string(1, (char)ch));
        }
        ch = GetCharPressed();
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) press("=");
    if (IsKeyPressed(KEY_BACKSPACE))                           press("DEL");
    if (IsKeyPressed(KEY_ESCAPE))                              press("C");
}

// ---------- Main ----------
int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Simple Calculator");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        handleKeyboard();

        BeginDrawing();
        ClearBackground(BG_COLOR);

        drawDisplay();

        Vector2 mouse = GetMousePosition();
        for (const Button& b : buttons) {
            Rectangle r = buttonRect(b);
            bool hover = CheckCollisionPointRec(mouse, r);
            if (hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                press(b.label);
            }
            drawButton(b, r, hover);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}