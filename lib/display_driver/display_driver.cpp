#include "display_driver.h"

//M5GFX display;

static lv_display_t* disp;
static uint16_t* draw_buf;


// Flush callback for M5Tab5
void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    M5.Display.pushImage(area->x1, area->y1, w, h, (uint16_t *)px_map);
    lv_display_flush_ready(disp);
}

static void lv_indev_read(lv_indev_t *indev_driver, lv_indev_data_t *data)
{
    auto touch = M5.Touch.getDetail();
    if (touch.isPressed()) {
        data->point.x = touch.x;
        data->point.y = touch.y;

        data->state = LV_INDEV_STATE_PRESSED;

        //Serial.printf("X: %d, Y: %d\n", touch.x, touch.y);
    }
    else
    {
        data->state = LV_INDEV_STATE_REL;
    }
}

// Required because of -D LV_TICK_CUSTOM=1 in platformio.ini
extern "C" uint32_t custom_tick_get(void) {
    return millis();
}

void display_init()
{
    auto cfg = M5.config();
    M5.begin(cfg);

    // 3. IMMEDIATELY dim the screen to 10% to save power
    M5.Display.setBrightness(30); 
    M5.Display.setRotation(1);
    M5.Display.fillScreen(0x000000); // Clear to black

    Serial.println(">>> M5Tab5 Started Successfully <<<");

    lv_init();

    // Allocate smaller buffer to save initial peak current
    size_t buf_size = 1280 * 40 * sizeof(uint16_t); 
    draw_buf = (uint16_t*)heap_caps_malloc(buf_size, MALLOC_CAP_SPIRAM);

    if (draw_buf == NULL) {
        Serial.println("PSRAM Allocation Failed!");
        while(1);
    }

    lv_tick_set_cb(custom_tick_get);

    disp = lv_display_create(1280, 720);
    lv_display_set_buffers(disp, draw_buf, NULL, buf_size, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(disp, my_disp_flush);

    //lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_90);

    // Create and Configure Input Device (Touch)
    lv_indev_t * indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, lv_indev_read); // Ensure lv_indev_read uses v9 signature
    lv_indev_set_display(indev, disp);


    Serial.println("LVGL Display Initialized");
}
