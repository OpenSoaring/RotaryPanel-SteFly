const char layout_test_name[] PROGMEM = "Test-Layout";

const PROGMEM struct key_struct layout_test[btnSize] = {
    // Rotary Panel: taken over from the Remote Stick layout of the same
    // name as a starting point; it may be changed independently of the stick
    // where both devices are used together and share the work.
/* Fn  */  { {0,'F'}, {0,'1'}, {0,'2'}},   
/* M   */  { {0,'M'}, {0,'3'}, {0,'4'}},   
/* X   */  { {0,'X'}, {0,'5'}, {0,'6'}},   
/* STF  (right knob push) */  { {0,'S'}, {0,'7'}, {0,'8'}},   
/* Enter (left knob push) */ { {0,KEY_RETURN},      KEY_STICK_RESET, {0,'9'}},  // push button of the left knob
/* Up    (left encoder +)  */{ {0,KEY_UP_ARROW},    {0, 0}, {0, -4}},
/* Down  (left encoder -)  */{ {0,KEY_DOWN_ARROW},  {0, 0}, {0, +4}},
/* Left  (right encoder +) */{ {0,KEY_LEFT_ARROW},  {0,-4}, {0,  0}},
/* Right (right encoder -) */{ {0,KEY_RIGHT_ARROW}, {0,+4}, {0,  0}},

/* PTT */  { -1 },   // not present on the panel
};
