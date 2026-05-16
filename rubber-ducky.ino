#include "HID-Project.h"
/*
  rubber-ducky.ino — Rubber Ducky for Arduino Pro Micro
  Copyright (C) 2026 Gonzalo Vattino

  This file is licensed under the GNU General Public License v3.0.
  See the repository LICENSE file for details: LICENSE
*/
#define SKIP_BUTTON 3
#ifndef KEY_NON_US_100
#define KEY_NON_US_100 KEY_NON_US_NUM
#endif

enum LayoutId {
  LAYOUT_ES,
  LAYOUT_LATAM
};

LayoutId activeLayout = LAYOUT_ES;

const char* SCRIPT = R"(
DELAY 1000
GUI r
DELAY 500
STRING cmd
DELAY 500
ENTER
DELAY 500
STRING echo "Arduino Pro Micro = Rubber Ducky []"
DELAY 500
ENTER
STRING echo "Spanish chars: áéíóúüñÁÉÍÓÚÜÑ¿¡"
DELAY 500
ENTER
)";

void setup() {
  Serial.begin(9600);
  pinMode(SKIP_BUTTON, INPUT_PULLUP);
  if (digitalRead(SKIP_BUTTON) == LOW){
    return 1;
  }
  pinMode(5, INPUT_PULLUP);
  pinMode(6, OUTPUT);
  pinMode(7, INPUT_PULLUP);

  if (digitalRead(5) == LOW) {
     activeLayout = LAYOUT_ES;
     Serial.println("ES");

  } else if (digitalRead(7) == LOW) {
    activeLayout = LAYOUT_LATAM;
     Serial.println("LATAM");
  }

  digitalWrite(6, LOW);
  Keyboard.begin();
  delay(1500);
  processScript(SCRIPT);
  Keyboard.end();
}

void processScript(const char* script) {
  String current_line = "";
  
  for (int i = 0; script[i] != '\0'; i++) {
    char c = script[i];
    
    if (c == '\n') {
      if (current_line.length() > 0) {
        processLine(current_line);
      }
      current_line = "";
    } else if (c != '\r') {
      current_line += c;
    }
  }
  
  if (current_line.length() > 0) {
    processLine(current_line);
  }
}

void processLine(String line) {
  line.trim();
  if (line.length() == 0) return;
  
  int space_pos = line.indexOf(" ");
  
  if (space_pos == -1) {
    pressKey(line);
  } else {
    String command = line.substring(0, space_pos);
    String args = line.substring(space_pos + 1);
    
    if (command == "STRING") {
      typeString(args.c_str());
    } else if (command == "DELAY") {
      delay(args.toInt());
    } else if (command == "REM") {
    } else {
      processModifiers(line);
    }
  }
  
   Keyboard.releaseAll();
}

void processModifiers(String keys) {
  String remaining = keys;
  
  while (remaining.length() > 0) {
    int space_pos = remaining.indexOf(" ");
    String key;
    
    if (space_pos == -1) {
      key = remaining;
      remaining = "";
    } else {
      key = remaining.substring(0, space_pos);
      remaining = remaining.substring(space_pos + 1);
    }
    
    pressKey(key);
    delay(5);
  }
}

enum KeyCmd : uint8_t {
  KEYCMD_NONE,
  KEYCMD_ENTER,
  KEYCMD_CTRL,
  KEYCMD_SHIFT,
  KEYCMD_ALT,
  KEYCMD_GUI,
  KEYCMD_UP,
  KEYCMD_DOWN,
  KEYCMD_LEFT,
  KEYCMD_RIGHT,
  KEYCMD_DELETE,
  KEYCMD_TAB,
  KEYCMD_ESC,
  KEYCMD_CAPSLOCK,
  KEYCMD_F1,
  KEYCMD_F2,
  KEYCMD_F3,
  KEYCMD_F4,
  KEYCMD_F5,
  KEYCMD_F6,
  KEYCMD_F7,
  KEYCMD_F8,
  KEYCMD_F9,
  KEYCMD_F10,
  KEYCMD_F11,
  KEYCMD_F12,
  KEYCMD_SPACE
};

static uint8_t parseKeyCmd(const String& key) {
  if (key == "ENTER") return KEYCMD_ENTER;
  if (key == "CTRL") return KEYCMD_CTRL;
  if (key == "SHIFT") return KEYCMD_SHIFT;
  if (key == "ALT") return KEYCMD_ALT;
  if (key == "GUI") return KEYCMD_GUI;
  if (key == "UP" || key == "UPARROW") return KEYCMD_UP;
  if (key == "DOWN" || key == "DOWNARROW") return KEYCMD_DOWN;
  if (key == "LEFT" || key == "LEFTARROW") return KEYCMD_LEFT;
  if (key == "RIGHT" || key == "RIGHTARROW") return KEYCMD_RIGHT;
  if (key == "DELETE") return KEYCMD_DELETE;
  if (key == "TAB") return KEYCMD_TAB;
  if (key == "ESC") return KEYCMD_ESC;
  if (key == "CAPSLOCK") return KEYCMD_CAPSLOCK;
  if (key == "F1") return KEYCMD_F1;
  if (key == "F2") return KEYCMD_F2;
  if (key == "F3") return KEYCMD_F3;
  if (key == "F4") return KEYCMD_F4;
  if (key == "F5") return KEYCMD_F5;
  if (key == "F6") return KEYCMD_F6;
  if (key == "F7") return KEYCMD_F7;
  if (key == "F8") return KEYCMD_F8;
  if (key == "F9") return KEYCMD_F9;
  if (key == "F10") return KEYCMD_F10;
  if (key == "F11") return KEYCMD_F11;
  if (key == "F12") return KEYCMD_F12;
  if (key == "SPACE") return KEYCMD_SPACE;
  return KEYCMD_NONE;
}

void pressKey(String key) {

  if (key.length() == 1) {
     Keyboard.press(key[0]);
    return;
  }

  key.toUpperCase();

  switch ((KeyCmd)parseKeyCmd(key)) {
    case KEYCMD_ENTER:     Keyboard.press(KEY_RETURN); break;
    case KEYCMD_CTRL:      Keyboard.press(KEY_LEFT_CTRL); break;
    case KEYCMD_SHIFT:     Keyboard.press(KEY_LEFT_SHIFT); break;
    case KEYCMD_ALT:       Keyboard.press(KEY_LEFT_ALT); break;
    case KEYCMD_GUI:       Keyboard.press(KEY_LEFT_GUI); break;
    case KEYCMD_UP:        Keyboard.press(KEY_UP_ARROW); break;
    case KEYCMD_DOWN:      Keyboard.press(KEY_DOWN_ARROW); break;
    case KEYCMD_LEFT:      Keyboard.press(KEY_LEFT_ARROW); break;
    case KEYCMD_RIGHT:     Keyboard.press(KEY_RIGHT_ARROW); break;
    case KEYCMD_DELETE:    Keyboard.press(KEY_DELETE); break;
    case KEYCMD_TAB:       Keyboard.press(KEY_TAB); break;
    case KEYCMD_ESC:       Keyboard.press(KEY_ESC); break;
    case KEYCMD_CAPSLOCK:  Keyboard.press(KEY_CAPS_LOCK); break;
    case KEYCMD_F1:        Keyboard.press(KEY_F1); break;
    case KEYCMD_F2:        Keyboard.press(KEY_F2); break;
    case KEYCMD_F3:        Keyboard.press(KEY_F3); break;
    case KEYCMD_F4:        Keyboard.press(KEY_F4); break;
    case KEYCMD_F5:        Keyboard.press(KEY_F5); break;
    case KEYCMD_F6:        Keyboard.press(KEY_F6); break;
    case KEYCMD_F7:        Keyboard.press(KEY_F7); break;
    case KEYCMD_F8:        Keyboard.press(KEY_F8); break;
    case KEYCMD_F9:        Keyboard.press(KEY_F9); break;
    case KEYCMD_F10:       Keyboard.press(KEY_F10); break;
    case KEYCMD_F11:       Keyboard.press(KEY_F11); break;
    case KEYCMD_F12:       Keyboard.press(KEY_F12); break;
    case KEYCMD_SPACE:     Keyboard.press(' '); break;
    default: break;
  }
}

void loop() {}

static const uint16_t MOD_SHIFT = 0x1000;
static const uint16_t MOD_ALTGR = 0x2000;

static const uint16_t DK_MASK_ES       = 0x0700;
static const uint16_t DK_CIRC_ES       = 0x0100;
static const uint16_t DK_ACUTE_ES      = 0x0200;
static const uint16_t DK_GRAVE_ES      = 0x0300;
static const uint16_t DK_TILDE_ES      = 0x0400;
static const uint16_t DK_DIAERESIS_ES  = 0x0500;

static const uint16_t DK_MASK_LA       = 0x0700;
static const uint16_t DK_CIRC_LA       = 0x0100;
static const uint16_t DK_ACUTE_LA      = 0x0200;
static const uint16_t DK_GRAVE_LA      = 0x0300;
static const uint16_t DK_DIAERESIS_LA  = 0x0400;

static inline uint16_t KC(uint16_t k) { return k; }
static inline uint16_t KC_S(uint16_t k) { return k | MOD_SHIFT; }
static inline uint16_t KC_A(uint16_t k) { return k | MOD_ALTGR; }
static inline uint16_t KC_SA(uint16_t k) { return k | MOD_SHIFT | MOD_ALTGR; }

static uint16_t lookupCommonAscii(uint16_t cp) {
  if (cp >= 'a' && cp <= 'z') return (uint16_t)(KEY_A + (cp - 'a'));
  if (cp >= 'A' && cp <= 'Z') return (uint16_t)(KEY_A + (cp - 'A')) | MOD_SHIFT;
  if (cp >= '1' && cp <= '9') return (uint16_t)(KEY_1 + (cp - '1'));
  if (cp == '0') return KEY_0;
  if (cp == ' ') return KEY_SPACE;
  return 0;
}

static uint16_t lookupControl(uint16_t cp) {
  if (cp == '\n') return KEY_ENTER;
  if (cp == '\t') return KEY_TAB;
  return 0;
}

static uint16_t lookupEs(uint16_t cp) {
  uint16_t kc = lookupControl(cp);
  if (kc) return kc;
  kc = lookupCommonAscii(cp);
  if (kc) return kc;

  switch (cp) {
    case '!': return KC_S(KEY_1);
    case '"': return KC_S(KEY_2);
    case '#': return KC_A(KEY_3);
    case '$': return KC_S(KEY_4);
    case '%': return KC_S(KEY_5);
    case '&': return KC_S(KEY_6);
    case '\'': return KEY_MINUS;
    case '(': return KC_S(KEY_8);
    case ')': return KC_S(KEY_9);
    case '*': return KC_S(KEY_RIGHT_BRACE);
    case '+': return KEY_RIGHT_BRACE;
    case ',': return KEY_COMMA;
    case '-': return KEY_SLASH;
    case '.': return KEY_PERIOD;
    case '/': return KC_S(KEY_7);
    case ':': return KC_S(KEY_PERIOD);
    case ';': return KC_S(KEY_COMMA);
    case '<': return KEY_NON_US_100;
    case '=': return KC_S(KEY_0);
    case '>': return KC_S(KEY_NON_US_100);
    case '?': return KC_S(KEY_MINUS);
    case '@': return KC_A(KEY_2);
    case '[': return KC_A(KEY_LEFT_BRACE);
    case '\\': return KC_A(KEY_TILDE);
    case ']': return KC_A(KEY_RIGHT_BRACE);
    case '^': return DK_CIRC_ES | KEY_SPACE;
    case '_': return KC_S(KEY_SLASH);
    case '`': return DK_GRAVE_ES | KEY_SPACE;
    case '{': return KC_A(KEY_QUOTE);
    case '|': return KC_A(KEY_1);
    case '}': return KC_A(KEY_BACKSLASH);
    case '~': return DK_TILDE_ES | KEY_SPACE;

    // Castellano (ISO-8859-1)
    case 0x00A1: return KEY_EQUAL;              // ¡
    case 0x00BF: return KEY_EQUAL;              // ¿
    case 0x00D1: return KC_S(KEY_SEMICOLON);    // Ñ
    case 0x00F1: return KEY_SEMICOLON;          // ñ
    case 0x00C1: return DK_ACUTE_ES | KC_S(KEY_A); // Á
    case 0x00C9: return DK_ACUTE_ES | KC_S(KEY_E); // É
    case 0x00CD: return DK_ACUTE_ES | KC_S(KEY_I); // Í
    case 0x00D3: return DK_ACUTE_ES | KC_S(KEY_O); // Ó
    case 0x00DA: return DK_ACUTE_ES | KC_S(KEY_U); // Ú
    case 0x00E1: return DK_ACUTE_ES | KEY_A;       // á
    case 0x00E9: return DK_ACUTE_ES | KEY_E;       // é
    case 0x00ED: return DK_ACUTE_ES | KEY_I;       // í
    case 0x00F3: return DK_ACUTE_ES | KEY_O;       // ó
    case 0x00FA: return DK_ACUTE_ES | KEY_U;       // ú
    case 0x00DC: return DK_DIAERESIS_ES | KC_S(KEY_U); // Ü
    case 0x00FC: return DK_DIAERESIS_ES | KEY_U;       // ü
  }
  return 0;
}

static uint16_t lookupLatam(uint16_t cp) {
  uint16_t kc = lookupControl(cp);
  if (kc) return kc;
  kc = lookupCommonAscii(cp);
  if (kc) return kc;

  switch (cp) {
    case '!': return KC_S(KEY_1);
    case '"': return KC_S(KEY_2);
    case '#': return KC_A(KEY_3);
    case '$': return KC_S(KEY_4);
    case '%': return KC_S(KEY_5);
    case '&': return KC_S(KEY_6);
    case '\'': return KEY_MINUS;
    case '(': return KC_S(KEY_8);
    case ')': return KC_S(KEY_9);
    case '*': return KC_S(KEY_RIGHT_BRACE);
    case '+': return KEY_RIGHT_BRACE;
    case ',': return KEY_COMMA;
    case '-': return KEY_SLASH;
    case '.': return KEY_PERIOD;
    case '/': return KC_S(KEY_7);
    case ':': return KC_S(KEY_PERIOD);
    case ';': return KC_S(KEY_COMMA);
    case '<': return KEY_NON_US_100;
    case '=': return KC_S(KEY_0);
    case '>': return KC_S(KEY_NON_US_100);
    case '?': return KC_S(KEY_MINUS);
    case '@': return KC_A(KEY_Q);
    case '[': return KC_S(KEY_QUOTE);
    case '\\': return KC_A(KEY_MINUS);
    case ']': return KC_S(KEY_BACKSLASH);
    case '^': return DK_CIRC_LA | KEY_SPACE;
    case '_': return KC_S(KEY_SLASH);
    case '`': return DK_GRAVE_LA | KEY_SPACE;
    case '{': return KEY_QUOTE;
    case '|': return KEY_TILDE;
    case '}': return KEY_BACKSLASH;
    case '~': return KC_A(KEY_RIGHT_BRACE);

    // Castellano (ISO-8859-1)
    case 0x00A1: return KC_S(KEY_EQUAL);        // ¡
    case 0x00BF: return KEY_EQUAL;              // ¿
    case 0x00D1: return KC_S(KEY_SEMICOLON);    // Ñ
    case 0x00F1: return KEY_SEMICOLON;          // ñ
    case 0x00C1: return DK_ACUTE_LA | KC_S(KEY_A); // Á
    case 0x00C9: return DK_ACUTE_LA | KC_S(KEY_E); // É
    case 0x00CD: return DK_ACUTE_LA | KC_S(KEY_I); // Í
    case 0x00D3: return DK_ACUTE_LA | KC_S(KEY_O); // Ó
    case 0x00DA: return DK_ACUTE_LA | KC_S(KEY_U); // Ú
    case 0x00E1: return DK_ACUTE_LA | KEY_A;       // á
    case 0x00E9: return DK_ACUTE_LA | KEY_E;       // é
    case 0x00ED: return DK_ACUTE_LA | KEY_I;       // í
    case 0x00F3: return DK_ACUTE_LA | KEY_O;       // ó
    case 0x00FA: return DK_ACUTE_LA | KEY_U;       // ú
    case 0x00DC: return DK_DIAERESIS_LA | KC_S(KEY_U); // Ü
    case 0x00FC: return DK_DIAERESIS_LA | KEY_U;       // ü
  }
  return 0;
}

static uint16_t deadkeyToKeycode(LayoutId layout, uint16_t deadBits) {
  if (layout == LAYOUT_ES) {
    if (deadBits == DK_CIRC_ES) return KC_S(KEY_LEFT_BRACE);
    if (deadBits == DK_ACUTE_ES) return KEY_QUOTE;
    if (deadBits == DK_GRAVE_ES) return KEY_LEFT_BRACE;
    if (deadBits == DK_TILDE_ES) return KC_A(KEY_4);
    if (deadBits == DK_DIAERESIS_ES) return KC_S(KEY_QUOTE);
  } else {
    if (deadBits == DK_CIRC_LA) return KC_A(KEY_QUOTE);
    if (deadBits == DK_ACUTE_LA) return KEY_LEFT_BRACE;
    if (deadBits == DK_GRAVE_LA) return KC_A(KEY_BACKSLASH);
    if (deadBits == DK_DIAERESIS_LA) return KC_S(KEY_LEFT_BRACE);
  }
  return 0;
}

static void sendKeycode(LayoutId layout, uint16_t kc) {
  if (!kc) return;

  uint16_t deadMask = (layout == LAYOUT_ES) ? DK_MASK_ES : DK_MASK_LA;
  uint16_t deadBits = kc & deadMask;

  if (deadBits) {
    uint16_t dk = deadkeyToKeycode(layout, deadBits);
    if (dk) {
      if (dk & MOD_SHIFT) Keyboard.press(KEY_LEFT_SHIFT);
      if (dk & MOD_ALTGR) Keyboard.press(KEY_RIGHT_ALT);

      Keyboard.press((KeyboardKeycode)(dk & 0xFF));
      Keyboard.releaseAll();
    }
    kc &= ~deadMask;
  }

  if (kc & MOD_SHIFT) Keyboard.press(KEY_LEFT_SHIFT);
  if (kc & MOD_ALTGR) Keyboard.press(KEY_RIGHT_ALT);

  Keyboard.press((KeyboardKeycode)(kc & 0xFF));
  Keyboard.releaseAll();
}

static void typeString(const char* s) {
  for (size_t i = 0; s[i] != '\0'; ) {
    uint8_t b0 = (uint8_t)s[i];
    uint16_t cp = 0;

    if (b0 < 0x80) {
      cp = b0;
      i += 1;
    } else if ((b0 & 0xE0) == 0xC0 && s[i + 1] != '\0') {
      uint8_t b1 = (uint8_t)s[i + 1];
      cp = (uint16_t)(((b0 & 0x1F) << 6) | (b1 & 0x3F));
      i += 2;
    } else {
      i += 1;
      continue;
    }

    uint16_t kc = (activeLayout == LAYOUT_ES) ? lookupEs(cp) : lookupLatam(cp);
    if (kc) sendKeycode(activeLayout, kc);
  }
}
