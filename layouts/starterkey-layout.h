const PROGMEM struct key_struct layout_starterkey[btnSize] = {
    // Rotary Panel: taken over from the Remote Stick layout of the same
    // name as a starting point; it may be changed independently of the stick
    // where both devices are used together and share the work.
    // Layout for sticks w/o Fn button (Fn is the engine starter key).
    //
    // w/o DblClick
/* Fn  */  { -1},                                                  // engine starter key, button hidden
/* M   */  { {0,KEY_F1},          {0,'M'},          0},            // QuickMenu and AudioMenu
/* X   */  { {0,KEY_ESC},         {0,'X'},          0}, // ESC and 'X' for Shutdown (or Quit)
/* STF  (right knob push) */  { KEY_TOGGLE_S_V,      KEY_MOUSE_SWITCH, 0},
/* Enter (left knob push) */ { {0,KEY_RETURN},      KEY_STICK_RESET,  0},             // push button of the left knob
/* Up    (left encoder +)  */{ {0,KEY_UP_ARROW},    {0, 0}, {0, -4}},
/* Down  (left encoder -)  */{ {0,KEY_DOWN_ARROW},  {0, 0}, {0, +4}},
/* Left  (right encoder +) */{ {0,KEY_LEFT_ARROW},  {0,-4}, {0,  0}},
/* Right (right encoder -) */{ {0,KEY_RIGHT_ARROW}, {0,+4}, {0,  0}},

/* PTT */  { -1 },   // not present on the panel
};
