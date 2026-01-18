// This project is based on https://github.com/nikthefix/M5Stack_Tab5_Arduino_Basic_LVGL_Demo by nikthefix

#include "display_driver.h"
#include "ui.h"



// This function name must match exactly the action name in EEZ Studio
// The "extern "C"" is required to bridge the C-style export to C++
extern "C" void action_change_brightness(lv_event_t * e) {
    // 1. Get the object that triggered the event (the Arc)
    lv_obj_t * arc = (lv_obj_t *)lv_event_get_target(e);
    
    // 2. Get the current value of the Arc (0 to 255)
    int32_t brightness = lv_arc_get_value(arc);

    if (brightness < 20) brightness = 20;
    
    // 3. Apply the brightness to the M5Tab5 Display
    M5.Display.setBrightness(brightness);
    
    // Optional: Print to serial for debugging
    Serial.printf("Brightness changed to: %d\n", brightness);

    // Assuming your label is named 'ui_BrightnessLabel' in EEZ Studio
    int percent = (brightness * 100) / 255;
    lv_label_set_text_fmt(objects.brightness_label, "%d%%", percent);
}

void setup()
{
    Serial.begin(115200);
    display_init();
    ui_init();
}

void loop()
{
    M5.update();
    lv_timer_handler();
    delay(1);
}
