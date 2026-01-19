// This project is based on https://github.com/nikthefix/M5Stack_Tab5_Arduino_Basic_LVGL_Demo by nikthefix

#include "display_driver.h"
#include "ui.h"
#include <WiFi.h>

#define SDIO2_CLK GPIO_NUM_12
#define SDIO2_CMD GPIO_NUM_13
#define SDIO2_D0  GPIO_NUM_11
#define SDIO2_D1  GPIO_NUM_10
#define SDIO2_D2  GPIO_NUM_9
#define SDIO2_D3  GPIO_NUM_8
#define SDIO2_RST GPIO_NUM_15

void update_clock() {
    auto t = M5.Rtc.getDateTime();

    //Serial.printf("Current Time: %02d:%02d:%02d\n", 
    //                t.time.hours, t.time.minutes, t.time.seconds);

    lv_label_set_text_fmt(objects.time_label, "%02d:%02d:%02d", 
                            t.time.hours, t.time.minutes, t.time.seconds);
}

void syncTime() {
    const char* ntpServer1 = "pool.ntp.org";
    const char* ntpServer2 = "time.nist.gov";
    const char* tzLondon   = "GMT0BST,M3.5.0/2,M10.5.0/3";
    
    if (M5.Rtc.isEnabled()) {
        Serial.println("RTC found and enabled!");
    } else {
        Serial.println("RTC NOT FOUND! Check I2C pins.");
        return;
    }

    configTzTime(tzLondon, ntpServer1, ntpServer2);
    
    struct tm timeinfo;
    // Wait up to 5 seconds for a valid sync
    for(int i=0; i<10; i++) {
        if(getLocalTime(&timeinfo)) {
            M5.Rtc.setDateTime(&timeinfo); // Force the hardware to match the internet
            Serial.println("RTC Synced Successfully!");
            Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");

            auto t = M5.Rtc.getDateTime();
            Serial.printf("RTC immediately after sync: %02d:%02d:%02d\n", 
                            t.time.hours, t.time.minutes, t.time.seconds);
            return;
        }
        delay(500);
    }
}

void wifi_init() {

   // --- WiFi and NTP Setup ---
    const char* ssid = "noaccess2";
    const char* password = "9958818684";

    Serial.println("Connecting to WiFi");
    WiFi.setPins(SDIO2_CLK, SDIO2_CMD, SDIO2_D0, SDIO2_D1, SDIO2_D2, SDIO2_D3, SDIO2_RST);

    // If you select the M5Tab5 board in Arduino IDE, you could use the default pins defined.
    // WiFi.setPins(BOARD_SDIO_ESP_HOSTED_CLK, BOARD_SDIO_ESP_HOSTED_CMD, BOARD_SDIO_ESP_HOSTED_D0,
    //              BOARD_SDIO_ESP_HOSTED_D1, BOARD_SDIO_ESP_HOSTED_D2, BOARD_SDIO_ESP_HOSTED_D3,
    //              BOARD_SDIO_ESP_HOSTED_RESET);

    // STA MODE
    WiFi.mode(WIFI_STA);
    Serial.println("WiFi mode set to STA");

    WiFi.begin(ssid, password);

    // Wait for connection (timeout after 10 seconds)
    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
        Serial.print(".");
        delay(500);
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nConnected!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());

        syncTime();

    } else {
        Serial.println("\nWiFi Failed - Using stored RTC time.");
    }
}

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

    // Call it first to initialize M5 and the display
    display_init();

    // Call wifi_init to connect to WiFi and sync time
    wifi_init();

   // Call it last to initialize the UI  
    ui_init();
}

void loop()
{
    M5.update();

    static uint32_t last_update = 0;
    if (millis() - last_update > 500) { 
        update_clock();
        last_update = millis();
    }

    lv_timer_handler();
    
    delay(5);
}
